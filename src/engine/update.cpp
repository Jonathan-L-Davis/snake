#include "main.h"
#include "io/keyboard.h"
#include "io/mouse.h"
#include "audio/audio.h"

#include <iostream>
#include <chrono>

#include "game/snake.h"

int BPM = 90;
constexpr int min_BPM =  60;
constexpr int max_BPM = 120;

std::chrono::time_point<std::chrono::system_clock> last_beat;
std::chrono::time_point<std::chrono::system_clock> last_pulse;

board b;

key up,down,left,right,escape,undo,reset;
mouse_t mouse;

gamestate_t gamestate = gamestate_t::load;

bool pause_request = false;
bool unpause_request = false;
bool paused = false;

bool any_key_pressed = false;

float volume = 1;
float volume_effects = 1;
float volume_music = 1;

std::chrono::time_point<std::chrono::system_clock> pause_time;

void update(double timeStep){
    
}
