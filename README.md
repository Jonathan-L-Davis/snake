# Snake bot programming competition!
Write bots in lua to fight in a competitive arena!<br>
Each bot must survive 1v1's in a bracket style competition until one can be named champion.<br>
One snake to rule them all!
## Building
There are a few dependencies to build the competition framework.<br>
If you run into ANY trouble building the code, open an issue. I will respond and fix issues as soon as possible.
### Setting up a linux system
I'm assuming your linux system has bash already installed.

sudo apt install libvulkan-dev liblua5.4-dev libglm-dev

You must also build & install SDL3 from source. I will post more details later. I have a custom build script I use for this.

### Setting up a windows system
Install git bash from here: https://gitforwindows.org/

Install The lunarG vulkan SDK from here: https://vulkan.lunarg.com/sdk/home#windows<br>
(version is 1.4.341.0 by default, you can change this with a command line flag, but that's not robust yet.


### Building on linux
    ./build
### Building on windows
    ./build --OS win


