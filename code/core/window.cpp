# include "window.h"

# include "imgui.h"
# include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

# include <iostream>

Window::Window(int w, int h)
{
    this->width = w;
    this->height = h;

    SDL_Init(SDL_INIT_EVERYTHING);
    IMG_Init(IMG_INIT_PNG);

    SDL_CreateWindowAndRenderer(w, h, 0, &win, &ren);
}

Window::~Window()
{
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    
    IMG_Quit();
    SDL_Quit();
}