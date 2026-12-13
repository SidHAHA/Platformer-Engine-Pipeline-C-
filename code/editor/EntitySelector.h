# ifndef ENTITYSELECTOR_H
# define ENTITYSELECTOR_H

# include "SDL.h"

# include "world/tile.h"
# include "entities/EntityRegistry.h"


namespace EntitySelector
{
    inline SDL_Texture* entitySelectorTexture = nullptr;
    inline int entitySelectorWidth = UNIT_SIZE * 4, entitySelectorHeight = UNIT_SIZE * 5;
    inline int displayScale = 4;

    void init(SDL_Renderer* ren);
    void display();
    
    void showWindow();
    void drawSelectorTexture();

    inline int hoverXU, hoverYU;
    inline int selectXU, selectYU;

    inline EntityType* selectedEntityType = nullptr;

    void takeInputs();
}


# endif