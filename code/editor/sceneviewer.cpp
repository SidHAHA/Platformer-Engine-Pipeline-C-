# include "sceneviewer.h"
# include "imgui.h"

# include "gfx/gfx.h"
# include "tileselector.h"
# include "EntitySelector.h"
# include "EditorTools.h"

// # include "entities/player.h"

# include <iostream>

void SceneViewer::init(SDL_Renderer* ren)
{
    sceneViewerTexture = SDL_CreateTexture(ren,
        SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
        sceneViewerWidth, sceneViewerHeight);
}

void SceneViewer::display()
{
    ImGui::Begin("Scene Viewer");
    
    drawSceneTexture();
    
    showSceneViewerWindow();

    takeSceneViewerInputs();

    if(
        ImGui::Button("Save", ImVec2(64, 32))
    ) {
        for(Room* r : RoomManager::roomList)
        {
            r->save();
        }
    }

    if(
        ImGui::Button("Load", ImVec2(64, 32))
    ) {
        // TEMPORARY
        RoomManager::roomList = List<Room*>(); // delete levels and reload them

        (new Room())->load("room1");
        (new Room())->load("room2");

        RoomManager::currentRoom = RoomManager::roomList.get(0);
        // RoomManager::currentRoom->createEntity(Player());
    }
    
    ImGui::End();
}

void SceneViewer::showSceneViewerWindow()
{
    // ImGui::SetNextWindowSize(ImVec2(sceneViewerWidth, sceneViewerHeight + 32),
    //     ImGuiCond_Once);     // REMOVED SO NO MORE NEED TO CHANGE AUTOMATICALLY
    
    // ImGui::Begin("Scene Viewer"); // MOVED TO display()


    // ImVec2 size = ImGui::GetContentRegionAvail(); // CHANGED SO NO MORE NEED TO CHANGE size 
    ImVec2 size = ImVec2(sceneViewerWidth, sceneViewerHeight); // FOR EVERY NEW ELEMENT ADDED
    ImVec2 pos = ImGui::GetCursorScreenPos();
    if(size.x > 0 && size.y > 0)
        ImGui::InvisibleButton("Scene Canvas", size,
        ImGuiButtonFlags_MouseButtonLeft
        | ImGuiButtonFlags_MouseButtonRight);
    
    
    ImDrawList* draw = ImGui::GetWindowDrawList();
    draw->AddImage((ImTextureID) sceneViewerTexture,
        pos, ImVec2(pos.x + size.x, pos.y + size.y));
    // FIXME: this scales the scene texture on resize
}

void SceneViewer::drawSceneTexture()
{
    Graphics::setDrawTarget(sceneViewerTexture);
    
    // # if tiles enabled
    drawTileMap();

    // # if entities enabled
    drawEntities();

    // TODO: draw gridline
    Graphics::setColor(255, 0, 0);
    Graphics::drawRect(
        (mouseHoverPos.x * UNIT_SIZE - camX) * zoom,
        (mouseHoverPos.y * UNIT_SIZE - camY) * zoom,
        UNIT_SIZE * zoom, UNIT_SIZE * zoom
    );
}

void SceneViewer::drawTileMap()
{
    // TEMP: background checker pattern
    // TODO: not draw all squares, but calculate the part to draw based on cam pos

    for(int j = 0; j < sceneViewerHeight / UNIT_SIZE; j++) {
        for(int i = 0; i < sceneViewerWidth / UNIT_SIZE; i++) {
            
            if((i+j) % 2 == 0)
                Graphics::setColor(155, 100, 155); // magenta
            else
                Graphics::setColor(100, 155, 155); // cyan
            
            Graphics::fillRect((i * UNIT_SIZE - camX) * zoom, (j * UNIT_SIZE - camY) * zoom,
                UNIT_SIZE * zoom, UNIT_SIZE * zoom);
        }
    }

    // TEMP room display

    for(Room* r : RoomManager::roomList)
    {
        // TEMP Room Rect Display
        Graphics::setColor(255, 255, 255, 50);
        Graphics::fillRect(
            (r->roomX * UNIT_SIZE - camX) * zoom,
            (r->roomY * UNIT_SIZE - camY) * zoom,
            r->widthUnit * UNIT_SIZE * zoom,
            r->heightUnit * UNIT_SIZE * zoom
        );

        for(int i = 0; i < r->widthUnit * r->heightUnit; i++)
        {
            int xu = i % r->widthUnit;
            int yu = i / r->widthUnit;
            
            TileID* tileId = r->getTileAtUnit(xu, yu).id;
            if(tileId == nullptr) continue;

            tileId->sprite.draw(
                ((r->roomX + xu) * UNIT_SIZE - camX) * zoom,
                ((r->roomY + yu) * UNIT_SIZE - camY) * zoom,
                UNIT_SIZE * zoom,
                UNIT_SIZE * zoom
                );

        }

        // Room Border Highliter (2 squares for pixel thickness)

        if(selectedRoom == r)
            Graphics::setColor(100, 100, 255);
        else
            Graphics::setColor(200, 200, 200);
        
        Graphics::drawRect(
            (r->roomX * UNIT_SIZE - camX) * zoom,
            (r->roomY * UNIT_SIZE - camY) * zoom,
            r->widthUnit * UNIT_SIZE * zoom,
            r->heightUnit * UNIT_SIZE * zoom
        );
        // Graphics::drawRect((r->roomX+1 - camX) * zoom, (r->roomY+1 - camY) * zoom,
        //     (r->widthUnit * UNIT_SIZE - 1) * zoom, (r->heightUnit * UNIT_SIZE - 1) * zoom);
    }
}

void SceneViewer::drawEntities()
{
    
}

// void SceneViewer::inputEditorState()
// {
//     if(ImGui::IsKeyPressed(ImGuiKey_P))
//         editorState = TILE_EDIT;
//     if(ImGui::IsKeyPressed(ImGuiKey_E))
//     {
//         editorState = ENTITY_EDIT;
//         std::cout << "2\n";
//     }    
//     if(ImGui::IsKeyPressed(ImGuiKey_R))
//         editorState = ROOM_SIZE_EDIT;
// }

void SceneViewer::takeSceneViewerInputs()
{
    // ImGui item (the last object called from imgui)
    // is assumed to be the image button here


    // Zooming

    if(ImGui::IsItemHovered())
    {
        // more zoom => everythings bigger
        zoom += ImGui::GetIO().MouseWheel * 0.1f;

        if (zoom < 0.1f) zoom = 0.1f;
        if (zoom > 6.0f) zoom = 6.0f;

        //
        ImVec2 mousePos = ImGui::GetIO().MousePos;
        mousePos.x -= ImGui::GetItemRectMin().x;
        mousePos.y -= ImGui::GetItemRectMin().y;

        int relativeX = mousePos.x / zoom + camX;
        int relativeY = mousePos.y / zoom + camY;

        mouseHoverPos = ImVec2(relativeX / UNIT_SIZE, relativeY / UNIT_SIZE);
    }


    // Moving

    if(ImGui::IsItemHovered() && ImGui::IsMouseDown(ImGuiMouseButton_Middle))
    {
        ImVec2 mouseDrag = ImGui::GetIO().MouseDelta;
        
        camX -= mouseDrag.x / zoom;
        camY -= mouseDrag.y / zoom;
    }
    

    // Set Mode

    EditorTools::inputEditorState();

    
    // Placing Tiles
    
    if(EditorTools::editorState == EditorTools::TILE_EDIT
        && ImGui::IsItemHovered()
        && ImGui::IsMouseDown(ImGuiMouseButton_Left)) // active => holding the element (image button here)
    {
        ImVec2 mousePos = ImGui::GetIO().MousePos;
        mousePos.x -= ImGui::GetItemRectMin().x;
        mousePos.y -= ImGui::GetItemRectMin().y;

        int relativeX = mousePos.x / zoom + camX; // world mouse x
        int relativeY = mousePos.y / zoom + camY; // world mouse y

        mouseHoverPos = ImVec2(relativeX / UNIT_SIZE, relativeY / UNIT_SIZE);

        // TEMP
        selectRoom(relativeX, relativeY);

        int rx = selectedRoom->roomX;
        int ry = selectedRoom->roomY;
        int rw = selectedRoom->widthUnit;
        int rh = selectedRoom->heightUnit;

        if(TileSelector::selectedTile != nullptr)
        {
            int tileXU = (relativeX/UNIT_SIZE - rx);
            int tileYU = (relativeY/UNIT_SIZE - ry);

            if(tileXU < 0 || tileYU < 0 || tileXU >= rw || tileYU >= rh)
                return; // out of bounds

            selectedRoom->tileMap[tileXU + tileYU * rw]
                = (TileSelector::selectedTile);
        }
    }


    // Placing Entities

    if(EditorTools::editorState == EditorTools::ENTITY_EDIT
        && ImGui::IsItemHovered()
        && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) // active => holding the element (image button here)
    {
        ImVec2 mousePos = ImGui::GetIO().MousePos;
        mousePos.x -= ImGui::GetItemRectMin().x;
        mousePos.y -= ImGui::GetItemRectMin().y;

        int relativeX = mousePos.x / zoom + camX; // world mouse x
        int relativeY = mousePos.y / zoom + camY; // world mouse y

        mouseHoverPos = ImVec2(relativeX / UNIT_SIZE, relativeY / UNIT_SIZE);

        // TEMP
        selectRoom(relativeX, relativeY);

        int rx = selectedRoom->roomX;
        int ry = selectedRoom->roomY;
        int rw = selectedRoom->widthUnit;
        int rh = selectedRoom->heightUnit;

        if(EntitySelector::selectedEntityType != nullptr)
        {
            int tileXU = (relativeX/UNIT_SIZE - rx);
            int tileYU = (relativeY/UNIT_SIZE - ry);

            if(tileXU < 0 || tileYU < 0 || tileXU >= rw || tileYU >= rh)
                return; // out of bounds

            Entity* e = EntitySelector::selectedEntityType->create();
            e->position = Vector2(tileXU * UNIT_SIZE, tileYU * UNIT_SIZE);
            selectedRoom->addEntity(e);
        }
    }


    // Pressing O takes to origin
    if(ImGui::IsKeyPressed(ImGuiKey_O))
        camX = camY = 0;
}

void SceneViewer::selectRoom(int mouseX, int mouseY)
{
    for(Room* r : RoomManager::roomList)
    {
        if((mouseX > r->roomX * UNIT_SIZE && mouseX < (r->roomX + r->widthUnit) * UNIT_SIZE)
            && (mouseY > r->roomY * UNIT_SIZE && mouseY < (r->roomY + r->heightUnit) * UNIT_SIZE))
            selectedRoom = r;
    }

    // std::cout << selectedRoom->roomName << "\n";
}