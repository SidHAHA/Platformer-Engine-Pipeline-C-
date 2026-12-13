# include "inputs.h"
# include "game.h"

# include "imgui_impl_sdl2.h"

Key::Key(const KeyCode& keyCode)
{
    this->keyCode = keyCode;
    // Input::keys.add(this);
}


bool Input::pressingKey(KeyCode keyCode)
{
    bool value = pressing[keyCode];
    
    if(!value) pressing.erase(keyCode);

    return value;
}

void Input::pollEvents()
{
    SDL_Event e;

    while(SDL_PollEvent(&e))
    {
        ImGui_ImplSDL2_ProcessEvent(&e);

        if(e.type == SDL_QUIT)
        {
            Game::stop();
            // TODO: instead of directly closing, ask on screen if player wishes to quit
        }

        if(e.type == SDL_KEYDOWN) // key presses
        {
            pressing[e.key.keysym.sym] = true;
        }

        if(e.type == SDL_KEYUP) // key releases
        {

            pressing.erase(e.key.keysym.sym);
        }
    }
}