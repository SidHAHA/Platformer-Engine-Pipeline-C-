# include "EntityRegistry.h"

EntityType::EntityType(std::string id, std::function<Entity* (void)> func)
{
    entityID = id;
    create = func;

    EntityManager::entityTypeList.add(this);
}