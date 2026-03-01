#pragma once

#include <string>
#include <vector>

#include "lua5.4/lua.hpp"
#include "glm/glm.hpp"

enum class direction : uint16_t{none = 0, up = 1, left = 2, down = 4, right = 8};

struct point{
    uint32_t x,y;
};

bool operator == (const point& a, const point& b);

struct cell_t{
    uint8_t data;
};

struct board;

struct snake{
    std::string name;
    std::vector<point> body;// 0 is the head. Could be nicer (faster) with a ring buffer, but ehh, don't feel like figuring out the indexing right now. Want to make it work. Might be better to use a vector long term so we can more easily feed it into an ML algo.
    uint32_t target_size;
    glm::vec4 color;
    lua_State* context;
    
    bool load_script(std::string);
    direction move(board& b);
    void unload_script();
    
};

struct board{
    std::vector<snake> snakes;
    std::vector<point> apples;
    
    cell_t& at(uint32_t x, uint32_t y);
    cell_t& at(point x);
    
    void move(std::vector<direction> D);
    
    board();
    ~board();
    
    void resize(uint32_t x, uint32_t y);
    
    uint32_t sizeX,sizeY;
    cell_t* tiles;
};

