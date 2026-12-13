# ifndef GFX_H
# define GFX_H

# include <SDL.h>
# include "core/window.h"
# include "utils/vector.h"

# include "imgui.h"
# include "imgui_impl_sdl2.h"
# include "imgui_impl_sdlrenderer2.h"

# include <string>

inline const int UNIT_SIZE = 16;
inline const int DISPLAY_WIDTH = 256, DISPLAY_HEIGHT = 224;
inline int scale = 3;

namespace Graphics
{
    // renderer initialization
    
    inline SDL_Renderer* ren = nullptr;
    inline SDL_Texture* displayBuffer = nullptr;
    inline SDL_Rect windowRect = {0, 0, DISPLAY_WIDTH * scale, DISPLAY_HEIGHT * scale};

    void getRendererFrom(const Window& window);


    // rendering frame

    void setBufferAsScreen();
    void clearScreen();
    void copyBufferToRenderer();

    void readyScreenForGui();
    void setDrawTarget(SDL_Texture* target);
    void showGui();

    void showScreen(); // shows both game buffer as well as gui

    //

    void setColor(int r, int g, int b, int a);
    void setColor(int r, int g, int b);

    void drawPoint(int x, int y);
    void drawPoint(Vector2 p);
    void drawLine(int x1, int y1, int x2, int y2);
    void drawLine(Vector2 p1, Vector2 p2);
    void drawRect(int x, int y, int w, int h);
    void fillRect(int x, int y, int w, int h);    
};

# endif