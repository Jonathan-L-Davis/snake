#pragma once

#include "graphics/vulkan/vulkan.h"

#include "snake.h"

std::vector<graphics::vulkan::Vertex> draw_board(const board& b);
