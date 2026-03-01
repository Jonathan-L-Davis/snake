#ifndef INIT_H
#define INIT_H

#include "util/util.h"
#include <cstdint>
#include <string>
#include <vector>

struct init_data_t{
    
    struct config_bools_t{
        bool general_loaded = false;
        bool config_loaded = false;
        bool graphics_loaded = false;
        bool graphics_initialized = false;
    };
    
    config_bools_t config_bools;
    
    struct rect{uint32_t x,y,h,w;};
    
    struct atlas_t{
        uint32_t h,w;
        rect player,wall_top,wall,camel_still,camel_up[4],camel_down[4],camel_left[4],mummy_still,mummy_up[3],mummy_down[3],mummy_left[3],fire,fire_out,bird_bath,floor[4],plate,door_open,door_closed,exit,notes,demon[4],fireball,spitball;
        
        rect plate_tick[16];
        
        // this is about as complicated as it looks. Basically don't touch unless you want to understand the whole encoding process & how the atlas is laid out & how walls are drawn.
        rect apple,head,flat,turn,tail;
    };
    
    atlas_t atlas;
    
    std::string name;
    std::string GPU;
    std::vector<std::string> GPUS_available;
};

extern init_data_t init_data;

#endif//INIT_H
