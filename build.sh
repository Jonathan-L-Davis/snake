#!/usr/bin/bash

# If I ever need to make multiple exe's for a project, it should be easy enough to make this a function. Simply make arg1 the exe name, and arg2 the array name.
# I'd probably need to add parameters for including and linking libraries though. Not a big deal, but a complication nonetheless.

Executable="snake"
Source_Files=(
    "main.cpp"
    
    "game/snake.cpp" "game/snake_draw.cpp"
    
    "engine/draw.cpp" "engine/init.cpp" "engine/input.cpp" "engine/update.cpp"
    "engine/io/keyboard.cpp" "engine/io/mouse.cpp"
    
    "audio/audio.cpp"
    
    "graphics/graphics.cpp"
    "graphics/imgui/imgui.cpp" "graphics/imgui/imgui_demo.cpp" "graphics/imgui/imgui_draw.cpp" "graphics/imgui/imgui_tables.cpp" "graphics/imgui/imgui_widgets.cpp"
    "graphics/imgui/imgui_impl_sdl3.cpp" "graphics/imgui/imgui_impl_vulkan.cpp" "graphics/imgui/misc/cpp/imgui_stdlib.cpp"
    "graphics/vulkan/vulkan.cpp"
    
    "util/xml/Markup.cpp" "util/file/file.cpp" "util/stb/stb_image.cpp" "util/tinywav/tinywav.cpp"
)

Object_Files=()

OS="lin"
VULKAN_DIR="/c/VulkanSDK/1.4.341.0"
LUA_I_DIR=""
LUA_L_DIR=""

while test $# -gt 0; do
    case $1 in
        "--OS")
            OS="$2";
            shift 2;
        ;;
        "--vk-dir")
            VULKAN_DIR="$2";
            shift 2;
        ;;
        "--lua-I-dir")
            LUA_I_DIR="$2";
            shift 2;
        ;;
        "--lua-L-dir")
            LUA_L_DIR="$2";
            shift 2;
        ;;
    esac
done

if [[ $OS != "lin" && $OS != "win" ]]; then
    echo "Provided invalid OS option: '${OS}'"
    echo "Valid options:"
    echo "    lin"
    echo "    win"
    exit -1
fi

if [[ $OS == "lin" ]]; then
    TRIPLE=""
    RPATH="-Wl,-rpath=\"\\\$ORIGIN\""
    COMPILER="zig c++"
    SYSTEM_INCLUDES="-I~/code/SDL/include -I/usr/include"
    LINK_DIRS="-L/usr/local/lib"
    LINK_LIBS="-lSDL3 -lX11 -lvulkan -llua5.4"
    if [[ $LUA_L_DIR ]]; then
        LUA_I_DIR=""
    fi
fi

if [[ $OS == "win" ]]; then
    Executable="${Executable}.exe"
    RPATH=""
    COMPILER="zig c++"
    SYSTEM_INCLUDES="-I${VULKAN_DIR}/Include"
    LINK_DIRS="-L${VULKAN_DIR}/Lib"
    LINK_LIBS="-lSDL3 -lvulkan-1"
fi

#STATIC_LINKS="${LUA_L_DIR}"

mkdir -p obj
for file in "${Source_Files[@]}" ; do
    
    if [[ $file =~ [[:space:]]+ ]] ; then
        echo "File path: \"$file\" Contains a space and should not. Build script does not support spaces in paths. Bash handles that poorly."
        exit 1
    fi
    
    object_file="obj/src/$(echo $file | sed -e 's/\.cpp/\.o/')"
    file="src/$file"
    
    path="$(dirname $file)"
    Object_Files+=( "${object_file}" )
    mkdir -p "obj/$path" # otherwise clang++/g++ complain about non-existing directory
    $COMPILER $TRIPLE -D MARKUP_STL "$file" -o "${object_file}" -std=c++20 -O0 -c -Isrc $SYSTEM_INCLUDES
done

for object in "${Object_Files[@]}" ; do
    file_glob+=" $object"
done

mkdir -p gen/
$COMPILER $TRIPLE $file_glob $STATIC_LINKS -o "gen/${Executable}" $LINK_DIRS $LINK_LIBS

mkdir -p res/shaders
glslc src/shader/vertex/shader.vert -o res/shaders/vert.spv
glslc src/shader/fragment/shader.frag -o res/shaders/frag.spv

cp -r res gen/
cp -r snakes gen/
cp config.xml gen/
cp common.lua gen/
