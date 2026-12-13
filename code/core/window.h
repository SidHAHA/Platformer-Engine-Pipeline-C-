# ifndef WINDOW_H
# define WINDOW_H

# include <SDL.h>
# include <SDL_image.h>


class Window
{
public:
    Window(int w, int h);
    ~Window();
    
    SDL_Window* getWindow() const {
        return win;
    }
    SDL_Renderer* getRenderer() const {
        return ren;
    }

private:
    SDL_Window* win;
    SDL_Renderer* ren;

    int width, height;
};

# endif