# ifndef ENTITY_H
# define ENTITY_H

# include "components/component.h"

# include "gfx/sprite.h"

# include "utils/vector.h"
# include "utils/list.h"

class Room;

class Entity
{
    friend class Room;

public:
    Vector2 position;
    Sprite icon;

    Entity() {}
    Entity(const Entity& toCopy) : position(toCopy.position), icon(toCopy.icon),
        m_room(toCopy.m_room), components(toCopy.components)
    {
        // !! components been copied, but their m_entity still points to old entity. so now we change them
        for(Component* c : components)
            c->m_entity = this;
    }

    virtual void update();
    virtual void render();

    Room* room()
    {
        return m_room;
    }
    
protected:
    Room* m_room;
    List<Component*> components;

public:
    template <typename T>
    T* add(T component)     // should instantiate while calling this too, like auto mover = entity.add(Mover());
    {
        T* comp = new T(component);
        
        comp->m_entity = this;

        components.add(comp);

        return comp;
    }
};

# endif