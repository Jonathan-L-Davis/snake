#include "main.h"
#include "graphics/graphics.h"
#include "init.h"

#define keyRegistrarDetails
#include "engine/io/keyboard.h"
extern keyRegistrar keyboard;
#define mouseRegistrarDetails
#include "io/mouse.h"
extern mouseRegistrar allMice;

#include "game/snake.h"
#include "game/snake_draw.h"

#include "audio/audio.h"
#include <cmath>

#include <thread>

#include <iostream>

extern key up,down,left,right,escape,undo,reset;
extern mouse_t mouse;

init_data_t init_data;

extern board b;

std::thread audio_thread;

bool load_atlas(std::string path){
    CMarkup atlas;
    if(!atlas.Load(path))
        return false;
    
    atlas.FindElem();
    
    init_data.atlas.h = std::stoi(atlas.GetAttrib("h"));
    init_data.atlas.w = std::stoi(atlas.GetAttrib("w"));
    
    if(atlas.FindChildElem("apple")){
        init_data.atlas.apple.x = std::stoi(atlas.GetChildAttrib("x"));
        init_data.atlas.apple.y = std::stoi(atlas.GetChildAttrib("y"));
        init_data.atlas.apple.h = std::stoi(atlas.GetChildAttrib("h"));
        init_data.atlas.apple.w = std::stoi(atlas.GetChildAttrib("w"));
    }else return false;
    
    if(atlas.FindChildElem("head")){
        init_data.atlas.head.x = std::stoi(atlas.GetChildAttrib("x"));
        init_data.atlas.head.y = std::stoi(atlas.GetChildAttrib("y"));
        init_data.atlas.head.h = std::stoi(atlas.GetChildAttrib("h"));
        init_data.atlas.head.w = std::stoi(atlas.GetChildAttrib("w"));
    }else return false;
    
    if(atlas.FindChildElem("flat")){
        init_data.atlas.flat.x = std::stoi(atlas.GetChildAttrib("x"));
        init_data.atlas.flat.y = std::stoi(atlas.GetChildAttrib("y"));
        init_data.atlas.flat.h = std::stoi(atlas.GetChildAttrib("h"));
        init_data.atlas.flat.w = std::stoi(atlas.GetChildAttrib("w"));
    }else return false;
    
    if(atlas.FindChildElem("turn")){
        init_data.atlas.turn.x = std::stoi(atlas.GetChildAttrib("x"));
        init_data.atlas.turn.y = std::stoi(atlas.GetChildAttrib("y"));
        init_data.atlas.turn.h = std::stoi(atlas.GetChildAttrib("h"));
        init_data.atlas.turn.w = std::stoi(atlas.GetChildAttrib("w"));
    }else return false;
    
    if(atlas.FindChildElem("tail")){
        init_data.atlas.tail.x = std::stoi(atlas.GetChildAttrib("x"));
        init_data.atlas.tail.y = std::stoi(atlas.GetChildAttrib("y"));
        init_data.atlas.tail.h = std::stoi(atlas.GetChildAttrib("h"));
        init_data.atlas.tail.w = std::stoi(atlas.GetChildAttrib("w"));
    }else return false;
    
    return true;
}

bool load_config(std::string path){
    CMarkup config;
    if(!config.Load(path))
        return false;
    
    if(config.FindChildElem("general")){
        config.IntoElem();
        
        if(config.FindChildElem("display-name"))
            init_data.name = config.GetChildData();
        init_data.config_bools.general_loaded = true;
        
        config.OutOfElem();
    }
    
    if(config.FindChildElem("atlas")){
        if( !load_atlas(config.GetChildAttrib("file")) ) std::cout << "Failed to load texture atlas. Will be unable to properly draw the snake game.\n";
    }
    
    if(config.FindChildElem("graphics")){
        config.IntoElem();
        
        if(config.FindChildElem("GPU"))
            init_data.GPU = config.GetChildData();
        
        init_data.config_bools.graphics_loaded = true;
        
        config.OutOfElem();
    }
    
    bool loaded_keybinds = false;
    if(config.FindChildElem("keybinds")){
        config.IntoElem();
        
        /*
        if(config.FindChildElem("GPU"))
            init_data.GPU = config.GetChildData();//*/
        
        loaded_keybinds = true;
        
        config.OutOfElem();
    }
    
    return true;
}

bool save_config(std::string path){
    CMarkup config;
    //config.save(path);
    return true;
}

void init(std::string title){
    
    init_data.config_bools.config_loaded = load_config("config.xml");
    init_data.config_bools.graphics_initialized = graphics::initialize();
    
    up.setKeys({SDLK_W,SDLK_UP});
    left.setKeys({SDLK_A,SDLK_LEFT});
    down.setKeys({SDLK_S,SDLK_DOWN});
    right.setKeys({SDLK_D,SDLK_RIGHT});
    escape.setKeys({SDLK_ESCAPE});
    undo.setKeys({SDLK_SPACE,SDLK_Z});
    reset.setKeys({SDLK_R});
    
    keyboard.registerKey(&up);
    keyboard.registerKey(&left);
    keyboard.registerKey(&down);
    keyboard.registerKey(&right);
    keyboard.registerKey(&escape);
    keyboard.registerKey(&undo);
    keyboard.registerKey(&reset);
    
    allMice.registerMouse(&mouse);
    
    if(!init_data.config_bools.config_loaded){
        std::cout << "Failed to load config file.\n";
        std::exit(-1);
    }
    
    if(!init_data.config_bools.graphics_initialized){
        std::cout << "Failed to complete initialization of graphics module.\n";
        std::exit(-1);
    }
    
    init_sound();
    audio_thread = std::thread(audio_func);
    
    srand(0);// literally doesn't matter. It's only used for randomness in the generation of floor tiles in the editor.
    
}

void terminate(){
    audio_thread.join();
    graphics::terminate();
    save_config("config.xml");
    
    // so we don't leak memory on exit.
    
}
