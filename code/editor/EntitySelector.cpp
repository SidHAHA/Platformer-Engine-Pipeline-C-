# include "EntitySelector.h"

# include "EditorTools.h"


void EntitySelector::init(SDL_Renderer* ren)
{
    entitySelectorTexture = SDL_CreateTexture(ren,
        SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET,
        entitySelectorWidth * displayScale, (entitySelectorHeight + UNIT_SIZE) * displayScale);
}

void EntitySelector::display()
{
    ImGui::Begin("Entity Selector");

    drawSelectorTexture();
    showWindow();
    
    takeInputs();

    ImGui::End();
}

void EntitySelector::showWindow()
{
    ImGui::SetNextWindowSize(ImVec2(entitySelectorWidth * displayScale,
        (entitySelectorHeight) * displayScale), ImGuiCond_Once);

    ImVec2 size = ImVec2(entitySelectorWidth * displayScale, entitySelectorHeight * displayScale);
    ImVec2 pos = ImGui::GetCursorScreenPos();

    if(size.x > 0 && size.y > 0)
        ImGui::InvisibleButton("Entities", size,
        ImGuiButtonFlags_MouseButtonLeft
        | ImGuiButtonFlags_MouseButtonRight);
    
    ImDrawList* draw = ImGui::GetWindowDrawList();
    draw->AddImage((ImTextureID) entitySelectorTexture,
        pos, ImVec2(pos.x + size.x, pos.y + size.y));
    
    // TEMP: EntityType Name Display
    for(int i = 0; i < EntityManager::entityTypeList.getSize(); i++)
    {
        EntityType* entityType = EntityManager::entityTypeList.get(i);

        draw->AddText(ImVec2(ImGui::GetItemRectMin().x + i * displayScale * UNIT_SIZE,
            ImGui::GetItemRectMin().y),
            IM_COL32(255, 255, 255, 255), entityType->entityID.c_str()); // TEMP text icon for now
    }
}

void EntitySelector::drawSelectorTexture()
{
    Graphics::setDrawTarget(entitySelectorTexture);

    int xEntityCount = entitySelectorWidth / UNIT_SIZE,
        yEntityCount = entitySelectorHeight / UNIT_SIZE;

    for(int i = 0; i < EntityManager::entityTypeList.getSize(); i++)
    {
        Entity* entity = EntityManager::entityTypeList.get(i)->create();

        entity->icon.draw((i % xEntityCount) * UNIT_SIZE * displayScale,
            (i / yEntityCount) * UNIT_SIZE * displayScale,
            UNIT_SIZE * displayScale, UNIT_SIZE * displayScale);
        
        // TODO: give a sprite icon display
        delete entity;
    }


    // Grid Lines

    Graphics::setColor(100, 100, 100);

    for(int i = 0; i < xEntityCount; i++) // vertical
        Graphics::drawLine(i * UNIT_SIZE * displayScale, 0,
            i * UNIT_SIZE * displayScale, entitySelectorHeight * displayScale);

    for(int j = 0; j < yEntityCount; j++) // horizontal
        Graphics::drawLine(0, j * UNIT_SIZE * displayScale,
            entitySelectorWidth * displayScale, j * UNIT_SIZE * displayScale);

    
    // Hover & Selection Rectangle

    Graphics::setColor(100, 100, 255);   // Hover
    Graphics::drawRect(hoverXU * UNIT_SIZE * displayScale,
        hoverYU * UNIT_SIZE * displayScale,
        UNIT_SIZE * displayScale, UNIT_SIZE * displayScale);

    Graphics::setColor(200, 100, 200);   // Selection
    Graphics::drawRect(selectXU * UNIT_SIZE * displayScale,
        selectYU * UNIT_SIZE * displayScale,
        UNIT_SIZE * displayScale, UNIT_SIZE * displayScale);
}

void EntitySelector::takeInputs()
{
    if(ImGui::IsItemHovered())
    {
        ImVec2 mousePos = ImGui::GetIO().MousePos;
        mousePos.x -= ImGui::GetItemRectMin().x;
        mousePos.y -= ImGui::GetItemRectMin().y;
        
        hoverXU = mousePos.x / (UNIT_SIZE * displayScale);
        hoverYU = mousePos.y / (UNIT_SIZE * displayScale);

        if(ImGui::IsItemClicked())
        {
            selectXU = hoverXU;
            selectYU = hoverYU;

            int selectIndex = hoverYU * entitySelectorWidth / UNIT_SIZE + hoverXU;

            if(selectIndex < EntityManager::entityTypeList.getSize())
            {
                selectedEntityType = (EntityManager::entityTypeList.get(selectIndex));

                EditorTools::editorState = EditorTools::ENTITY_EDIT;
            }

            else selectedEntityType = nullptr;
        }
    }
}