# include "sprite.h"

void Sprite::load(const std::string& path)
{
    SDL_Surface* surf = IMG_Load(path.c_str());

    if(surf == NULL)
    {
        std::cout << IMG_GetError() << std::endl;
        return;
    }

    width = surf->w;
    height = surf->h;
    src = {0, 0, width, height};

    tex = SDL_CreateTextureFromSurface(Graphics::ren, surf);
    SDL_FreeSurface(surf);
}

Sprite Sprite::changeTo(const Sprite& sprite)
{
    // copy a sprite but without changing direction

    tex = sprite.tex;
    src = sprite.src;
    
    width = sprite.width;
    height = sprite.height;

    return *this;
}

void Sprite::draw(int x, int y, int w, int h) const
{
    SDL_Rect dest = {x, y, w, h};
    
    SDL_RenderCopyEx(Graphics::ren, tex,
        &src, &dest,
        0, NULL,
        xFlip ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE);
        
    // TODO: only handles xflip for now
}

void Sprite::draw(int x, int y) const
{
    draw(x, y, width, height);
}

void Sprite::draw(Vector2 position) const
{
    draw(position.x, position.y);
}


// sprite sheet


void SpriteSheet::load(const std::string& path)
{
    sheet.load(path);
}

Sprite SpriteSheet::get(int x, int y)
{
    Sprite s;
    s.tex = sheet.tex;

    s.width = s.height = unit;

    s.src = {x * unit, y * unit, s.width, s.height};

    return s;
}

Sprite SpriteSheet::get(int x, int y, int w, int h)
{
    Sprite s;
    s.tex = sheet.tex;

    s.width = w * unit;
    s.height = h * unit;

    s.src = {x * unit, y * unit, s.width, s.height};

    return s;
}