# include "room.h"

# include <fstream>


void Room::save()
{
    std::ofstream roomFile(roomName + ".lvl");

    if(!roomFile) {
        std::cerr << "ERROR CREATING ROOM FILE FOR " << roomName << ".lvl\n";
        return;
    }

    roomFile << roomX << "\n";
    roomFile << roomY << "\n";
    roomFile << widthUnit << "\n";
    roomFile << heightUnit << "\n";

    for(int j = 0; j < heightUnit; j++) {
        for(int i = 0; i < widthUnit; i++)
        {
            TileID* tileId = tileMap[i + j * widthUnit];
            
            roomFile << (tileId != nullptr ? tileId->tileCode : -1) << ",";
        }
        roomFile << "\n";
    }

    roomFile.close();

    std::cout << "RoomFile " << roomName << ".lvl saved!\n";
}

void Room::load(std::string name)
{
    std::ifstream roomFile(name + ".lvl");
    
    std::string line;

    std::getline(roomFile, line);
    roomX = std::stoi(line); // std::stoi Parses String to Integer
    std::getline(roomFile, line);
    roomY = std::stoi(line);
    std::getline(roomFile, line);
    widthUnit = std::stoi(line);
    std::getline(roomFile, line);
    heightUnit = std::stoi(line);

    createRoom(name, roomX, roomY, widthUnit, heightUnit);
    
    // ERROR BELOW

    for(int j = 0; j < heightUnit; j++)
    {
        std::getline(roomFile, line);
        
        int lineChar = 0;

        for(int i = 0; i < widthUnit; i++)
        {
            std::string token = "";
            
            for(; lineChar < line.size(); lineChar++)
            {
                if(line[lineChar] == ',')
                {
                    lineChar++; // Skip That Char
                    break; // End Token
                }
                
                else token += line[lineChar];
            }

            std::cout << token << ";\n";


            int tileCode = std::stoi(token);

            tileMap[i + j * widthUnit] = Tiles::getTileID(tileCode);
        }
    }

    std::cout << "RoomFile " << roomName << " loaded\n";
}

void Room::createRoom(std::string name, int xu, int yu, int w, int h)
{
    roomName = name;
    roomX = xu;
    roomY = yu;
    widthUnit = w;
    heightUnit = h;
    
    tileMap = new TileID*[w*h](); // Array of Pointers

    RoomManager::roomList.add(this);

    // save(); // TEMP
}


void Room::update()
{
    for(Entity* e : entities)
        e->update();
}

void Room::render()
{
    drawMap();

    for(Entity* e : entities)
        e->render();
}


void Room::drawMap()
{
    for(int j = 0; j < heightUnit; j++)
    {
        for(int i = 0; i < widthUnit; i++)
        {
            Tile t = getTileAtUnit(i, j);
            t.render();
        }
    }
}

Tile Room::getTileAtUnit(int xu, int yu)
{
    Tile tempTile = Tile(Vector2(xu, yu), tileMap[xu + yu * widthUnit]);

    // tempTile.id = tileMap[xu + yu * widthUnit];

    return tempTile;
}

Tile Room::getTileAt(int x, int y)
{
    return getTileAtUnit(x % UNIT_SIZE, y % UNIT_SIZE);
}

Room::~Room()
{
    delete[] tileMap;
}