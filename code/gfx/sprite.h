# ifndef SPRITE_H
# define SPRITE_H

# include <SDL.h>
# include <SDL_image.h>

# include "gfx.h"
# include "utils/vector.h"

# include <iostream>

class Sprite
{
private:
    // SDL_Rect dest;
public:
    SDL_Texture* tex = nullptr;
    
    SDL_Rect src;
    int width, height;

    bool xFlip = false;
    
    void load(const std::string& path);

    Sprite changeTo(const Sprite& sprite);
    
    void draw(int x, int y, int w, int h) const;
    void draw(int x, int y) const;
    void draw(Vector2 position) const;
};

class SpriteSheet
{
public:
    int unit = 16;
    Sprite sheet;

    void load(const std::string& path);
    
    Sprite get(int x, int y);
    Sprite get(int x, int y, int w, int h);
};

# endif