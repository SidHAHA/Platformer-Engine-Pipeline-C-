# ifndef ENTITYREGISTRY_H
# define ENTITYREGISTRY_H

# include <string>
# include <functional>

# include "utils/vector.h"
# include "utils/list.h"

// # include "entity.h"
# include "player.h"
# include "Goomba.h"


class EntityType
{
public:
    EntityType() {}
    EntityType(std::string id, std::function<Entity* (void)> func);

    std::string entityID;
    std::function<Entity* (void)> create; // to be defined individually for every entitiy later
};

namespace EntityManager
{
    inline List<EntityType*> entityTypeList;

    inline EntityType player( "Player", [](){return new Player();} );
    inline EntityType goomba( "Goomba", [](){return new Goomba();} );
    // ... and so on
};

# endif