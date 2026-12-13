# ifndef TILECREATOR_H
# define TILECREATOR_H

// Pops Up when creating new Tile ID or editting existing (from Tile Selector window)
// This can access a spritesheet/sprite (type the filename of the png),
// then change the x, y, w, h of the sprite thru the window parameters.
// The changed sprite will show on the side tileTextureDisplay.
// We can also add & remove the Vertices for the Collider through here,
// which also displays on the tileTextureDisplay

# include "SDL.h"

# include "world/tile.h"

namespace TileCreator
{
    inline bool windowOpen = false;

    inline SDL_Texture* tileTextureDisplay = nullptr;
    inline int displayScale = 2;
    inline ImVec2 displaySize = ImVec2(UNIT_SIZE * 2 * displayScale, UNIT_SIZE * 2 * displayScale);

    inline char ssFileName[128] = "";
    inline int ssXU, ssYU, ssWU = 1, ssHU = 1;
    
    inline TileID selectedTileID; // Tile temporarily being editted / created
    inline SpriteSheet ss;
    inline Sprite sprite;

    void init(SDL_Renderer* ren);
    void display();
    void drawTileTextureDisplay();
    
    void loadTileTexture();
};

# endif