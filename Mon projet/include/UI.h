#ifndef UI_H
#define UI_H
#include <SDL3/SDL.h>
#include "imgui.h"
#include "backends/imgui_impl_sdl3.h"
#include "backends/imgui_impl_sdlrenderer3.h"

class UI{
    public:
        void Init(SDL_Window*win,SDL_Renderer*ren);
        void CleanUp();
        void DrawControls(float*speed,bool*pause);
};
#endif