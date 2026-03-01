#include "audio.h"
#include "main.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_audio.h>
#include <map>
#include <vector>
#include <mutex>

#include "util/util.h"

#include <cassert>

SDL_AudioSpec spec;
SDL_AudioStream *stream = NULL;

constexpr int sample_rate = 44100;
constexpr int minimum_audio = 1024;
constexpr int num_output_channels = 2;

std::mutex M;

struct audio_index{
    std::string instrument;
    uint32_t idx;
    float volume;
};

std::vector<audio_index> audio_indices;
std::map<std::string,std::vector<float>> instruments;
std::map<std::string,uint32_t> fade_idxs;

bool loop_playing(){
    for(auto idx:audio_indices)
        if(idx.instrument=="loop")
            return true;
    return false;
}

void audio_func(){
    
    while(!quit){
        
        if (SDL_GetAudioStreamQueued(stream) < minimum_audio) {
            std::scoped_lock L(M);
            static float samples[minimum_audio*num_output_channels];
            
            std::memset(samples,0,minimum_audio*num_output_channels*sizeof(float));
            
            for(audio_index& index : audio_indices ){
                for(int i = 0; i < minimum_audio; i++){
                    
                    const std::vector<float>& instrument = instruments[index.instrument];
                    
                    int samples_left = instrument.size()/num_output_channels-(index.idx+1);
                    
                    auto fade_idx = fade_idxs[index.instrument];
                    float fade_out_factor = 1.f;
                    
                    if(samples_left<=fade_idx){
                        fade_out_factor = samples_left/float(fade_idx);
                    }
                    
                    for( int j = 0; j < num_output_channels; j++){
                        samples[i*num_output_channels+j] += fade_out_factor*index.volume*instrument[index.idx*num_output_channels+j];
                    }
                    index.idx += 1;
                    
                    
                    
                    if( samples_left<=0 ){
                        if(index.instrument=="loop")
                            index.idx=0;
                        else
                            break;
                    }
                }
            }
            
            // erases any sound that has finished playing. This way we don't play instruments for too long/access bad memory.
            for(int i = ((int)audio_indices.size())-1; i >= 0;  i--){
                const std::vector<float>& instrument = instruments[audio_indices[i].instrument];
                
                if( num_output_channels*audio_indices[i].idx>=instrument.size() ){
                    audio_indices.erase(audio_indices.begin()+i);
                }
            }
            /* feed the new data to the stream. It will queue at the end, and trickle out as the hardware needs more data. */
            SDL_PutAudioStreamData(stream, samples, 4*minimum_audio*num_output_channels);
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }
    
}

void populate_sound_vec(std::vector<float>& sound, std::string file_name, float volume = 1){
    
    TinyWav wav;
    tinywav_open_read(&wav, file_name.c_str(), TW_SPLIT);
    
    int block_size = 512;
    float *samples = new float[wav.numChannels*block_size];
    
    float** samplePtrs = new float*[wav.numChannels];
    for (int j = 0; j < wav.numChannels; ++j) {
        samplePtrs[j] = samples + j*block_size;
    }
    
    int num_samples_read = tinywav_read_f(&wav, samplePtrs, block_size);
    while( num_samples_read > 0 ){
        for(int i = 0; i < num_samples_read; i++){
            
            assert(wav.numChannels>0&&"How can you have 0 or negative audio channels?!\n");
            
            int q = std::min((int)wav.numChannels,num_output_channels);
            for(int j = 0; j < q; j++)
                sound.push_back(volume*samplePtrs[j][i]);
            
            // simply averages the existing channels. Can substitute q to only average played channels.
            float sum = 0.f;
            for(int j = 0; j < wav.numChannels; j++)
                sum += samplePtrs[j][i];
            float avg = (sum)/float(wav.numChannels);
            
            // fills remaining output channels with the average sample.
            int channels_left = std::max(num_output_channels-q,0);
            for(int j = 0; j < channels_left; j++){
                sound.push_back(volume*avg);
            }
        }
        num_samples_read = tinywav_read_f(&wav, samplePtrs, block_size);
    }
    
    delete[] samplePtrs;
    delete[] samples;
    
    tinywav_close_read(&wav);
}

void load_sound(){
    CMarkup audio;
    audio.Load("res/audio/audio.xml");
    
    while(audio.FindChildElem("sound")){
        
        std::string name = audio.GetChildAttrib("name");
        std::string file = audio.GetChildAttrib("file");
        std::string volume_str = audio.GetChildAttrib("volume");
        std::string fade_out = audio.GetChildAttrib("fade_out");
        
        // not a fan of try catch blocks, but that's how these functions report failures.
        float volume = 1.f;
        try{
            volume = std::stod(volume_str);
        }catch(...){volume=1.f;std::cout << "failed to load volume\n";}
        
        uint32_t fade_idx = 0;
        try{
            fade_idx = std::stoi(fade_out);
        }catch(...){fade_idx=0;std::cout << "failed to load fade_out\n";}
        
        
        
        std::vector<float> sound;
        
        populate_sound_vec(sound,"res/audio/"+file,volume);
        
        instruments[name] = sound;
        fade_idxs[name] = fade_idx;
        
    }
    
}

void init_sound(){
    if (!SDL_Init(SDL_INIT_AUDIO))
    {
        printf("Error: SDL_Init(): %s\n", SDL_GetError());
        return;
    }
    
    spec.channels = num_output_channels;
    spec.format = SDL_AUDIO_F32;
    spec.freq = sample_rate;
    
    stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
    SDL_ResumeAudioStreamDevice(stream);
    
    load_sound();
    
    play_sound("loop");
    
}

void play_sound(std::string sound_name, float volume){
    std::scoped_lock L(M);
    if(instruments.contains(sound_name))
    audio_indices.push_back({sound_name,0,volume});
}
