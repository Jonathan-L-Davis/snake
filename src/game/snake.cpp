#include "snake.h"
#include <assert.h>
#include <iostream>

bool snake::load_script(std::string file_name){
    context = luaL_newstate();
    
    luaL_dofile(context,"common.lua");
    
    // eventually we will be doing a lot more stuff here, but this is fine for now.
    
    luaL_dofile(context,file_name.c_str());
    
    return true;
}

direction snake::move(board& b){
    direction retMe;
    
    luaL_dostring(context,"board = {}");
    std::string init_str = "for x = 1, " + std::to_string(b.sizeX) + " do\n    board[x] = {}\n    for y = 1, " + std::to_string(b.sizeX) + " do\n        board[x][y] = 0\n    end\nend";
    
    luaL_dostring(context,init_str.c_str());
    
    for( int x = 0; x < b.sizeX; x++ ){
        for( int y = 0; y < b.sizeY; y++ ){
            std::string doStr = "board["+std::to_string(y+1)+"]["+std::to_string(y+1)+"] = " + std::to_string((int)b.at(x,y).data);
            
            luaL_dostring(context,init_str.c_str());
            
        }
    }
    
    luaL_dostring(context,"snakes = {}");
    
    lua_getglobal(context, "move");
    lua_pcall(context,0,1,0);
    
    retMe = (direction)lua_tonumber(context,-1);
    
    return retMe;
}

void snake::unload_script(){
    lua_close(context);
    context = nullptr;
}

board::board(){
    sizeX = 0;
    sizeY = 0;
    tiles = nullptr;
}

void board::resize(uint32_t x, uint32_t y){
    
    if(tiles) delete[] tiles;
    this->tiles = nullptr;
    
    sizeX = x;
    sizeY = y;
    
    if(x*y==0)return;
    tiles = new cell_t[x*y];
}

board::~board(){
    
    if(this->tiles==nullptr)return;
    
    delete[] this->tiles;
    this->tiles = nullptr;
}

bool operator ==(const point& a, const point& b){
    return a.x == b.x && a.y == b.y;
}

cell_t& board::at(uint32_t x, uint32_t y){
    assert( x < sizeX && y< sizeY && "You exceeded the maximum bounds of the array.");
    return tiles[(sizeX)*y+x];
}

cell_t& board::at(point pos){
    assert( pos.x < sizeX && pos.y< sizeY && "You exceeded the maximum bounds of the array.");
    return tiles[(sizeX)*pos.y+pos.x];
}

void board::move(std::vector<direction> D){
    assert(snakes.size()==D.size()&&"Number of snakes and moves provided doesn't match.");
    
    // remove tails from the snakes
    for(snake& S:snakes){
        if(S.target_size<=S.body.size() && S.body.size() > 0){
            point tail = S.body[S.body.size()-1];
            
            S.body.resize((unsigned)S.body.size()-1);
        }
    }
    
    // add new head to snake
    for( int i = 0; i < snakes.size(); i++ ){
        snake& S = snakes[i];
        direction d = D[i];
        
        if(S.target_size==0) continue;
        
        if(S.target_size>S.body.size()){
            point new_head = S.body[0];
            
            if(d == direction::up)
                new_head.y -= 1;
            if(d == direction::down)
                new_head.y += 1;
            if(d == direction::left)
                new_head.x -= 1;
            if(d == direction::right)
                new_head.x += 1;
            
            if(new_head.x>=sizeX||new_head.y>=sizeY){
                S.target_size = 0;
            }
            
            S.body.insert(S.body.begin(),new_head);
            
            point head = S.body[0];
            
            if(head.x >= sizeX or head.y >= sizeY){
                S.target_size = 0;// kills the snake (you went out of bounds).
                continue;
            }
        }
    }
    
    // set board state to 0; can be replaced with a memset call.
    for( int x = 0; x < sizeX; x++ ){
        for( int y = 0; y < sizeY; y++ ){
            at(x,y).data = 0;
        }
    }
    
    // mark apples
    for( const point A:apples ){
        at(A).data |= 2;
    }
    
    // mark bodies
    for(const snake& S:snakes){
        for(int i = 1; i < S.body.size(); i++){
            at(S.body[i]).data |= 1;
        }
    }
    
    // check for head on body collisions
    for(snake& S:snakes){
        if(S.target_size==0) continue;
        point head = S.body[0];
        
        if(at(head).data&1){
            S.target_size = 0;
        }
    }
    
    // check for head on head collisions
    for(int i = 0; i < snakes.size(); i++){
        snake& S = snakes[i];
        if(S.target_size==0) continue;
        point head = S.body[0];
        for( int j = 0; j < snakes.size(); j++){
            if(j==i) continue;
            const snake& S2 = snakes[j];
            if(S2.body.size()==0) continue;
            point head2 = S2.body[0];
            if(head==head2){// theres the obvious optimization here, where we could skip double checking & set both snakes to dead, but this works & is simpler for now.
                S.target_size = 0;
            }
        }
    }
    
    // mark heads
    for(const snake& S:snakes){
        if(S.target_size==0) continue;
        point head = S.body[0];
        at(head).data |= 1;
    }
    
    // check apple consumption
    for(snake& S:snakes){
        if(S.body.size()==0||S.target_size==0) continue;// dead snakes don't get fed.
        point head = S.body[0];
        
        // since only one snake can consume any given apple, we delete after consumption.
        
        if(at(head).data&2){
            S.target_size++;
        }
        
        for( int i = ((signed)apples.size())-1; i >= 0; i-- ){
            if(head==apples[i])
                apples.erase(apples.begin()+i);
        }
        
    }
}

