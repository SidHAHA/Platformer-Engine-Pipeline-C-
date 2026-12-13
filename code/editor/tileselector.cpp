# include "tileselector.h"

# include "EditorTools.h"
# include "TileCreator.h"

void TileSelector::init(SDL_Renderer* ren)
{
    loadTiles();

    tileSelectorTexture = SDL_CreateTexture(ren,
        SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
        tileSelectorWidth * displayScale, (tileSelectorHeight + UNIT_SIZE) * displayScale);
}

void TileSelector::display()
{
    ImGui::Begin("Tile Selector");

    drawTileSelectorTexture();

    showTileSelectorWindow();

    takeInputs();

    if(ImGui::Button("Create", ImVec2(64, 32)))
        TileCreator::windowOpen = true;

    ImGui::End();
}

void TileSelector::loadTiles()
{
    // TEMP
    SpriteSheet ss;
    TileID tile1(true), tile2(true), tile3, tile4(true),
        tile5, tile6, tile7;
    
    ss.load("assets/tempsheet.png");
    
    tile1.sprite = ss.get(1, 0); // grasstop
    tile2.sprite = ss.get(1, 1); // ground
    tile3.sprite = ss.get(1, 2); // sky
    tile4.sprite = ss.get(2, 2); // rock
    
    tile5.collider.colliderShape.vertices.add(Vector2(0, 0));
    tile5.collider.colliderShape.vertices.add(Vector2(UNIT_SIZE / 2, UNIT_SIZE));
    tile5.collider.colliderShape.vertices.add(Vector2(0, UNIT_SIZE));

    tile6.collider.colliderShape.vertices.add(Vector2(UNIT_SIZE / 2, 0));
    tile6.collider.colliderShape.vertices.add(Vector2(UNIT_SIZE, UNIT_SIZE));
    tile6.collider.colliderShape.vertices.add(Vector2(UNIT_SIZE / 2, UNIT_SIZE));

    tile7.collider.colliderShape.vertices.add(Vector2(0, UNIT_SIZE - 2));
    tile7.collider.colliderShape.vertices.add(Vector2(UNIT_SIZE, UNIT_SIZE - 2));
    tile7.collider.colliderShape.vertices.add(Vector2(UNIT_SIZE, UNIT_SIZE));
    tile7.collider.colliderShape.vertices.add(Vector2(0, UNIT_SIZE));
    
    Tiles::createTileID(tile1);
    Tiles::createTileID(tile2);
    Tiles::createTileID(tile3);
    Tiles::createTileID(tile4);
    Tiles::createTileID(tile5);
    Tiles::createTileID(tile6);
    Tiles::createTileID(tile7);
}

void TileSelector::showTileSelectorWindow()
{
    ImGui::SetNextWindowSize(ImVec2(tileSelectorWidth * displayScale,
        (tileSelectorHeight + UNIT_SIZE) * displayScale), ImGuiCond_Once);
    // ImGui::Begin("Tile Selector");

    // ImVec2 size = ImGui::GetContentRegionAvail();
    ImVec2 size = ImVec2(tileSelectorWidth * displayScale, tileSelectorHeight * displayScale);
    ImVec2 pos = ImGui::GetCursorScreenPos();
    
    if(size.x > 0 && size.y > 0)
        ImGui::InvisibleButton("Tiles", size,
        ImGuiButtonFlags_MouseButtonLeft
        | ImGuiButtonFlags_MouseButtonRight);
    
    ImDrawList* draw = ImGui::GetWindowDrawList();
    draw->AddImage((ImTextureID) tileSelectorTexture,
        pos, ImVec2(pos.x + size.x, pos.y + size.y));
}

void TileSelector::drawTileSelectorTexture()
{
    Graphics::setDrawTarget(tileSelectorTexture);

    int xTilesCount = tileSelectorWidth / UNIT_SIZE,
        yTilesCount = tileSelectorHeight / UNIT_SIZE;

    for(int i = 0; i < Tiles::tileIDList.getSize(); i++)
    {
        Tiles::tileIDList.get(i)->sprite.draw((i % xTilesCount) * UNIT_SIZE * displayScale,
            (i / xTilesCount) * UNIT_SIZE * displayScale,
            UNIT_SIZE * displayScale, UNIT_SIZE * displayScale);

        Graphics::setColor(255, 0, 0);
        Tiles::tileIDList.get(i)->collider.colliderShape.draw(Vector2(
            (i % xTilesCount) * UNIT_SIZE * displayScale,
            (i / xTilesCount) * UNIT_SIZE * displayScale
        ));
    }

    if(selectedTile != nullptr)
        selectedTile->sprite.draw(0, tileSelectorHeight * displayScale,
            UNIT_SIZE*displayScale, UNIT_SIZE*displayScale);
    

    // Grid Lines

    Graphics::setColor(100, 100, 100);

    for(int i = 0; i < xTilesCount; i++) // vertical
        Graphics::drawLine(i * UNIT_SIZE * displayScale, 0,
            i * UNIT_SIZE * displayScale, tileSelectorHeight * displayScale);

    for(int j = 0; j < yTilesCount; j++) // horizontal
        Graphics::drawLine(0, j * UNIT_SIZE * displayScale,
            tileSelectorWidth * displayScale, j * UNIT_SIZE * displayScale);
    
    
    // Hover & Selection Rectangles
    
    Graphics::setColor(100, 100, 255);   // Hover
    Graphics::drawRect(hoverXU * UNIT_SIZE * displayScale,
        hoverYU * UNIT_SIZE * displayScale,
        UNIT_SIZE * displayScale, UNIT_SIZE * displayScale);

    Graphics::setColor(200, 100, 200);   // Selection
    Graphics::drawRect(selectXU * UNIT_SIZE * displayScale,
        selectYU * UNIT_SIZE * displayScale,
        UNIT_SIZE * displayScale, UNIT_SIZE * displayScale);

}

void TileSelector::takeInputs()
{
    if(ImGui::IsItemHovered())
    {
        ImVec2 mousePos = ImGui::GetIO().MousePos;
        // returns the absolute pos on window.
        // we want mouse pos relative to texture
        mousePos.x -= ImGui::GetItemRectMin().x;
        mousePos.y -= ImGui::GetItemRectMin().y;
        // item rect min -> top left of the IMAGE BUTTON
        // didnt use GetWindowPos() because that gives
        // positionof the WINDOW instead of 

        hoverXU = mousePos.x / (UNIT_SIZE * displayScale);
        hoverYU = mousePos.y / (UNIT_SIZE * displayScale);
        
        std::cout << "HHHH\n";

        if(ImGui::IsItemClicked())
        {
            selectXU = hoverXU;
            selectYU = hoverYU;



            int selectIndex = hoverYU * tileSelectorWidth / UNIT_SIZE + hoverXU;

            if(selectIndex < Tiles::tileIDList.getSize())
            {
                selectedTile = (Tiles::tileIDList.get(selectIndex));

                EditorTools::editorState = EditorTools::TILE_EDIT;
            }
            
            else selectedTile = nullptr;
        }
    }
}