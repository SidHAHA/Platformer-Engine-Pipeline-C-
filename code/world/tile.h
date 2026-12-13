# ifndef TILE_H
# define TILE_H

# include "gfx/sprite.h"
# include "components/collider.h"

# include "utils/list.h"

class TileID // identity of the tile, i.e, shape, collider, behaviour
{
public:
    TileID()
    {
        // tileCode = tileIDCount++; // assigns then increases
        
        // tileIDList.add(this);
    }

    TileID(bool) // TEMP
    {
        // TileID();
        collider = Collider(true);
    }

    int tileCode = -1;
    Sprite sprite;
    Collider collider; // FIXME: Tile is NOT an entity... how do we give it a collider component????
    // TODO: tile behaviour (hot tiles, slippery tiles, sticky tiles, etc.... maybe...)
    bool isSlope = false;
};

namespace Tiles
{
    inline int tileIDCount = 0;
    inline List<TileID*> tileIDList;

    inline void createTileID(TileID tileID)
    {
        TileID* newTileID = new TileID(tileID); // Create A Copy Of tileID In Memory

        newTileID->tileCode = tileIDCount++; // Assinging ID Code

        tileIDList.add(newTileID);
    }

    inline TileID* getTileID(int code)
    {
        if(code == -1)
            return nullptr;
        
        for(TileID* t : tileIDList)
        {
            if(t->tileCode == code)
                return t;
        }
    }
};

class Tile
{
public:
    Tile() {}
    Tile(Vector2 pos, TileID* _id)
    {
        gridPosition = pos;
        id = _id;
    }

    TileID* id;
    Vector2 gridPosition;

    void render()
    {
        id->sprite.draw(gridPosition * UNIT_SIZE);

        Graphics::setColor(0, 0, 255);
        id->collider.colliderShape.draw(gridPosition * UNIT_SIZE);
    }
};

# endif