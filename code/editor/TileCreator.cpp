# include "TileCreator.h"

void TileCreator::init(SDL_Renderer* ren)
{
    tileTextureDisplay = SDL_CreateTexture(ren,
        SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
        UNIT_SIZE * 2, UNIT_SIZE * 2);
}

void TileCreator::display()
{
    ImGui::Begin("Tile Creator");
    
    loadTileTexture();


    // Tile Display

    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::InvisibleButton("Tile Display", displaySize);

    drawTileTextureDisplay();

    ImDrawList* draw = ImGui::GetWindowDrawList();
    draw->AddImage((ImTextureID) tileTextureDisplay,
        pos, ImVec2(pos.x + displaySize.x, pos.y + displaySize.y));

    
    // SpriteSheet Inputs

    ImGui::InputText("SpriteSheet", ssFileName, sizeof(ssFileName));
    ImGui::InputInt("x", &ssXU);
    ImGui::InputInt("y", &ssYU);
    ImGui::InputInt("w", &ssWU);
    ImGui::InputInt("h", &ssHU);
    

    // Collider Inputs

    Shape& col = selectedTileID.collider.colliderShape;

    for(int i = 0; i < col.vertices.getSize(); i++)
    {
        Vector2& v = col.vertices.get(i);

        ImGui::InputFloat((std::string ("vx") + std::to_string(i)).c_str(), &(v.x));
        ImGui::InputFloat((std::string ("vy") + std::to_string(i)).c_str(), &(v.y));
        
        if(ImGui::Button("Remove"))
        {
            col.vertices.remove(v);
            
            break;
        }
    }

    if(ImGui::Button("Add Vertice"))
    {
        col.vertices.add(Vector2(0, 0));
    }    


    // Save Button
    if(ImGui::Button("Save", ImVec2(64, 32)))
    {
        windowOpen = false;
    }

    ImGui::End();
}

void TileCreator::drawTileTextureDisplay()
{
    Graphics::setDrawTarget(tileTextureDisplay);

    sprite.draw(0, 0, UNIT_SIZE * displayScale, UNIT_SIZE * displayScale);
}

void TileCreator::loadTileTexture()
{
    // TODO: do something to make this happen only when ssFileName changed (not every second)
    ss.load(std::string("assets/") + ssFileName + ".png");

    sprite = ss.get(ssXU, ssYU, ssWU, ssHU);
}