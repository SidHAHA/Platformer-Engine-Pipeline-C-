# ifndef COMPONENT_H
# define COMPONENT_H

// # include "entities/entity.h"

class Entity;

class Component
{
    friend class Entity;

protected:
    Entity* m_entity = nullptr;

public:
    virtual void update() {};
    virtual void render() {}; // probably mostly for debugging? idk do your thang

    Component() {}
};

# endif