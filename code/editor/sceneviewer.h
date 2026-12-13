# ifndef SCENEVIEWER_H
# define SCENEVIEWER_H

//      SCENE VIEWER is the screen where we see all the rooms and how they connect,
// their tilemaps, entities (in case of mario, rooms of the present level)
// you can drag and scroll around, zoom in and out, and edit the scene, i.e, any room
// and add or delete tiles, entities, change their position, add rooms, change their size
// or position in the world

# include "SDL.h"

# include "world/room.h"

namespace SceneViewer
{
    inline int sceneViewerWidth = 640, sceneViewerHeight = 480;

    inline float camX = 0, camY = 0;
    inline float zoom = 1.0f;

    inline ImVec2 mouseHoverPos = ImVec2(-1, -1);

    inline SDL_Texture* sceneViewerTexture = nullptr;
    // TODO: make the whole scene (every room, everything) one texture,
    // and part of the scene being shown on screen as another texture
    
    void init(SDL_Renderer* ren);
    void display();
    void takeSceneViewerInputs();
    
    void showSceneViewerWindow();
    
    // drawing on scene texture
    void drawTileMap();
    void drawEntities();
    void drawSceneTexture();
    
    inline Room* selectedRoom = nullptr; // Room being editted
    void selectRoom(int mouseX, int mouseY);
}


# endif