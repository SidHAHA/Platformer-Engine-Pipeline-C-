# ifndef GAME_H
# define GAME_H

# include "window.h"

namespace Game
{
    // for game program
    inline bool running = false;

    void start();
    void stop();
    void run();

    // objects
    inline Window* window;

    // for game
    void init();
    void update();
    void render();

    // editor
    enum Mode {GAME, EDITOR};
    inline Mode mode = GAME;
}

# endif