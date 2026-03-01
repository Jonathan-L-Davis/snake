#include "main.h"
#include "io/keyboard.h"
#include "io/mouse.h"
#include "init.h"

#include "graphics/graphics.h"
#include "graphics/imgui/imgui.h"
#include "graphics/imgui/imgui_impl_sdl3.h"
#include "graphics/imgui/misc/cpp/imgui_stdlib.h"

#include "graphics/vulkan/vulkan.h"

#include "game/snake.h"
#include "game/snake_draw.h"

#include <filesystem>
#include <algorithm>
#include <cstdint>
#include <vector>
#include <cmath>
#include <set>

extern board b;
struct SDL_Window;
extern SDL_Window* window;
extern graphics::vulkan::UniformBufferObject ubo;


extern mouse_t mouse;

float FOV = 45;

std::vector<uint16_t> index_quads(std::vector<graphics::vulkan::Vertex> tris){
    std::vector<uint16_t> retMe;
    
    assert( (tris.size()%4)==0 );
    
    for( int i = 0; i < tris.size()/4; i++ ){
        retMe.push_back(i*4+0);
        retMe.push_back(i*4+1);
        retMe.push_back(i*4+2);
        retMe.push_back(i*4+2);
        retMe.push_back(i*4+3);
        retMe.push_back(i*4+0);
    }
    
    return retMe;
}

void set_uniforms(glm::vec3 pos, glm::vec3 target, glm::vec3 up){
    int width, height;
    SDL_GetWindowSize(window, &width, &height);
    float aspect_ratio = height/(float)width;
    ubo.model = glm::rotate(glm::mat4(1.0f), 0 * glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
    ubo.view = glm::lookAt( pos, target, up);
    ubo.proj = glm::perspective(glm::radians(FOV), width / (float) height, 0.1f, 100.0f);
    ubo.proj[1][1] *= -1;
}

std::vector<graphics::vulkan::Vertex> raster_board(){
    
    set_uniforms( {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, -1.0f, 0.0f});
    
    return draw_board(b);
}

void render_board(){
    
    auto tris = raster_board();
    
    graphics::vulkan::upload_tris(tris,index_quads(tris));
}

std::string bot1,bot2;

void UI(){
    ImGui::Begin("Controls");
    
    if(ImGui::Button("Play")){
        b.resize(10,10);
        b.apples.resize(0);
        b.snakes.resize(0);
        
        snake S;
        S.body.push_back({(unsigned)rand()%10,(unsigned)rand()%10});
        S.target_size = 5;
        b.snakes.push_back(S);
    }
    
    if(b.snakes.size()==1){
        if(ImGui::Button("up")) b.move({direction::up});
        if(ImGui::Button("left")) b.move({direction::left});
        if(ImGui::Button("down")) b.move({direction::down});
        if(ImGui::Button("right")) b.move({direction::right});
    }
    
    ImGui::InputText("Bot 1 script",&bot1);
    ImGui::InputText("Bot 2 script",&bot2);
    
    if(ImGui::Button("Bot match")){
        b.resize(10,10);
        b.apples.resize(0);
        b.snakes.resize(0);
        
        uint32_t x1 = rand()%10;
        uint32_t y1 = rand()%10;
        uint32_t x2 = (x1+5)%10;
        uint32_t y2 = (y1+0)%10;
        
        snake S;
        S.body = { {x1,y1} };
        S.target_size = 5;
        S.load_script(bot1);
        b.snakes.push_back(S);
        S.body = { {x2,y2} };
        S.load_script(bot2);
        b.snakes.push_back(S);
    }
    
    if(ImGui::Button("Bot step")){
        std::vector<direction> moves;
        
        for( int i = 0; i < b.snakes.size(); i++ ){
            moves.push_back(b.snakes[i].move(b));
        }
        
        b.move(moves);
        
    }
    
    ImGui::End();
}

void draw(){
    graphics::start_frame();
    
    UI();
    
    render_board();
    
    if(b.apples.size()==0&&b.tiles!=nullptr) b.apples.push_back({rand()%b.sizeX,rand()%b.sizeY});
    
    graphics::end_frame();
}
