# ifndef TILESELECTOR_H
# define TILESELECTOR_H

// TILE SELECTOR is the place where we have all the existing TileIDs
// (containing tile sprite, collider shape, and behaviours if any)
// or create a new TileID. we can sort them into categories as well.
// All created TileIDs get put into a meta file for this editor.
// We also select the tileid to be used in sceneviewer from here.

# include "SDL.h"

# include "world/tile.h"
# include "utils/list.h"

namespace TileSelector
{
    inline SDL_Texture* tileSelectorTexture = nullptr;
    inline int tileSelectorWidth = UNIT_SIZE * 4, tileSelectorHeight = UNIT_SIZE * 5;
    inline int displayScale = 4;
    
    inline TileID* selectedTile = nullptr;
    // TODO: make this a list so we can select multiple tiles at once
    inline int hoverXU, hoverYU;
    inline int selectXU, selectYU;

    void init(SDL_Renderer* ren);
    void display();
    void takeInputs();

    void showTileSelectorWindow();

    // loading created tiles from meta file
    void loadTiles();

    void drawTileSelectorTexture();
};

# endif