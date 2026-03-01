#include "snake_draw.h"
#include "init.h"

std::array<glm::vec2,4> get_tex_coords(init_data_t::rect R, float w, float h){
    std::array<glm::vec2,4> retMe;
    
    retMe[0] = {float(R.x    +.001f)/w,float(R.y    +.001f)/h};
    retMe[1] = {float(R.x+R.w-.001f)/w,float(R.y    +.001f)/h};
    retMe[2] = {float(R.x+R.w-.001f)/w,float(R.y+R.h-.001f)/h};
    retMe[3] = {float(R.x    +.001f)/w,float(R.y+R.h-.001f)/h};
    
    return retMe;
}

std::array<glm::vec2,4> flip_tex_X(std::array<glm::vec2,4> flipMe){
    std::array<glm::vec2,4> retMe;
    
    retMe[0] = flipMe[1];
    retMe[1] = flipMe[0];
    retMe[2] = flipMe[3];
    retMe[3] = flipMe[2];
    
    return retMe;
}

std::array<glm::vec2,4> flip_tex_Y(std::array<glm::vec2,4> flipMe){
    std::array<glm::vec2,4> retMe;
    
    retMe[0] = flipMe[3];
    retMe[1] = flipMe[2];
    retMe[2] = flipMe[1];
    retMe[3] = flipMe[0];
    
    return retMe;
}

// I know. These 2 functions are backwards. I will fix this *eventually*.
std::array<glm::vec2,4> rotate_tex_CW(std::array<glm::vec2,4> flipMe){
    std::array<glm::vec2,4> retMe;
    
    retMe[0] = flipMe[1];
    retMe[1] = flipMe[2];
    retMe[2] = flipMe[3];
    retMe[3] = flipMe[0];
    
    return retMe;
}

std::array<glm::vec2,4> rotate_tex_CCW(std::array<glm::vec2,4> flipMe){
    std::array<glm::vec2,4> retMe;
    
    retMe[0] = flipMe[3];
    retMe[1] = flipMe[0];
    retMe[2] = flipMe[1];
    retMe[3] = flipMe[2];
    
    return retMe;
}

std::vector<graphics::vulkan::Vertex> draw_board(const board& b){
    const init_data_t::atlas_t& atlas = init_data.atlas;
    std::array<glm::vec2,4> texel;
    glm::vec4 color = {.5,1,.3,1};// will vary by snake
    
    float x0 = -.5;
    float x1 =  .5;
    float y0 = -.5;
    float y1 =  .5;
    
    float dX = b.sizeX/-2.f;
    float dY = b.sizeY/-2.f;
    
    float depth = 20;
    
    std::vector<graphics::vulkan::Vertex> retMe;
    
    // draw tails
    for(const snake& S : b.snakes){
        if(S.body.size()<=1) continue;
        
        texel = get_tex_coords(atlas.tail,atlas.w,atlas.h);
        
        auto end_idx = S.body.size()-1;
        
        point tail = S.body[end_idx];
        point next = S.body[end_idx-1];
        
        if(tail.y<next.y) texel = rotate_tex_CCW(texel);
        else if(tail.y>next.y) texel = rotate_tex_CW(texel);
        else if(tail.x>next.x) texel = flip_tex_X(texel);
        
        float x = S.body[end_idx].x;
        float y = S.body[end_idx].y;
        retMe.push_back({{x0+x+dX, y0+y+dY, depth}, color, texel[0]});
        retMe.push_back({{x1+x+dX, y0+y+dY, depth}, color, texel[1]});
        retMe.push_back({{x1+x+dX, y1+y+dY, depth}, color, texel[2]});
        retMe.push_back({{x0+x+dX, y1+y+dY, depth}, color, texel[3]});
    }
    
    // draw bodies
    for(const snake& S : b.snakes){
        for( int i = 1; i+1 < S.body.size(); i++){
            
            point body = S.body[i];
            point next = S.body[i-1];
            point prev = S.body[i+1];
            
            if(next.y==prev.y) texel = get_tex_coords(atlas.flat,atlas.w,atlas.h);
            else if(next.x==prev.x) texel = rotate_tex_CCW(get_tex_coords(atlas.flat,atlas.w,atlas.h));
            else{
                // could probably do this with only 2 if's now that I look at it.
                
                texel = get_tex_coords(atlas.turn,atlas.w,atlas.h);
                
                bool up = (prev.y<body.y||next.y<body.y), left = (prev.x<body.x||next.x<body.x), down = (prev.y>body.y||next.y>body.y), right = (prev.x>body.x||next.x>body.x);
                
                if( up  &&left  ) texel = texel;
                if( up  &&right ) texel = flip_tex_X(texel);
                if( left&&down  ) texel = flip_tex_Y(texel);
                if( down&&right ) texel = flip_tex_Y(flip_tex_X(texel));
                
            }
            
            float x = S.body[i].x;
            float y = S.body[i].y;
            retMe.push_back({{x0+x+dX, y0+y+dY, depth}, color, texel[0]});
            retMe.push_back({{x1+x+dX, y0+y+dY, depth}, color, texel[1]});
            retMe.push_back({{x1+x+dX, y1+y+dY, depth}, color, texel[2]});
            retMe.push_back({{x0+x+dX, y1+y+dY, depth}, color, texel[3]});
        }
    }
    
    // draw apples
    texel = get_tex_coords(atlas.apple,atlas.w,atlas.h);
    for(const point& A : b.apples){
        float x = A.x;
        float y = A.y;
        retMe.push_back({{x0+x+dX, y0+y+dY, depth}, {1,1,1,1}, texel[0]});
        retMe.push_back({{x1+x+dX, y0+y+dY, depth}, {1,1,1,1}, texel[1]});
        retMe.push_back({{x1+x+dX, y1+y+dY, depth}, {1,1,1,1}, texel[2]});
        retMe.push_back({{x0+x+dX, y1+y+dY, depth}, {1,1,1,1}, texel[3]});
    }
    
    // draw heads
    for(const snake& S : b.snakes){
        
        texel = rotate_tex_CW(get_tex_coords(atlas.head,atlas.w,atlas.h));
        
        if(S.body.size()<1) continue;
        
        point head = S.body[0];
        
        float x = head.x;
        float y = head.y;
        
        if(S.body.size()==1){
            texel = get_tex_coords(atlas.head,atlas.w,atlas.h);
            retMe.push_back({{x0+x+dX, y0+y+dY, depth}, color, texel[0]});
            retMe.push_back({{x1+x+dX, y0+y+dY, depth}, color, texel[1]});
            retMe.push_back({{x1+x+dX, y1+y+dY, depth}, color, texel[2]});
            retMe.push_back({{x0+x+dX, y1+y+dY, depth}, color, texel[3]});
            continue;
        }
        point next = S.body[1];
        
        if(head.y<next.y) texel = rotate_tex_CCW(texel);
        else if(head.y>next.y) texel = rotate_tex_CW(texel);
        else if(head.x>next.x) texel = flip_tex_X(texel);
        retMe.push_back({{x0+x+dX, y0+y+dY, depth}, color, texel[0]});
        retMe.push_back({{x1+x+dX, y0+y+dY, depth}, color, texel[1]});
        retMe.push_back({{x1+x+dX, y1+y+dY, depth}, color, texel[2]});
        retMe.push_back({{x0+x+dX, y1+y+dY, depth}, color, texel[3]});
    }
    
    return retMe;
}

