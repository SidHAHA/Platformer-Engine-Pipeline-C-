# ifndef TIME_H
# define TIME_H

# include <SDL2/SDL.h>

namespace Timer
{
    inline int getMilliTime()
    {
        return SDL_GetTicks();
    }
};

# endif