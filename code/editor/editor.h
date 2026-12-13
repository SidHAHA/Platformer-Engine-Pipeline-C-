# ifndef EDITOR_H
# define EDITOR_H

# include "gfx/gfx.h"

# include <iostream>
# include <math.h>

# include "SDL.h"

# include "imgui.h"
# include "imgui_impl_sdl2.h"
# include "imgui_impl_sdlrenderer2.h"

# include "sceneviewer.h"
# include "tileselector.h"
# include "EntitySelector.h"
# include "TileCreator.h"

namespace Editor
{
    void init(SDL_Renderer* ren);

    void displayEditor();
};

# endif