# ifndef ROOM_H
# define ROOM_H

# include "tile.h"
# include "entities/entity.h"

# include "utils/list.h"
# include <string.h>



namespace RoomManager
{
    inline List<Room*> roomList;
    
    inline Room* currentRoom = nullptr;
};

class Room
{
public:
    std::string roomName;

    int roomX, roomY;
    int widthUnit, heightUnit;

    void save();
    void load(std::string name);
    void createRoom(std::string name, int xu, int yu, int w, int h);

    void update();
    void render();

    void drawMap();

    TileID** tileMap = nullptr; // Array of Pointers
    Tile getTileAt(int x, int y);
    Tile getTileAtUnit(int xu, int yu);

    List<Entity*> entities;
    
    template <typename T>
    T* createEntity(T entity)   // for instantaneos definition
    {
        T* e = new T(entity); // creates a copy of entity at address e 
                             // (because T entity gets deleted after scope)
                            // (FIXED: MADE A COPY CONSTRUCTOR FOR THIS)
        e->m_room = this;
        
        entities.add(e);
        
        return e;
    }
     
    template <typename T>
    void addEntity(T* entity)  // for adding an existing one
    {
        entity->m_room = this;

        entities.add(entity);
    }

    ~Room();
};

# endif