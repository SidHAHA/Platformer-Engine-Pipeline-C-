# include "entity.h"

void Entity::update()
{
    for(Component* c : components)
        c->update();
}

void Entity::render()
{
    for(Component* c : components)
        c->render();
}