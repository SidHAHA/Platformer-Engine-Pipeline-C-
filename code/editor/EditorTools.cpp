# include "EditorTools.h"

# include "imgui.h"

void EditorTools::inputEditorState()
{
    if(ImGui::IsKeyPressed(ImGuiKey_P))
        editorState = TILE_EDIT;
    if(ImGui::IsKeyPressed(ImGuiKey_E))
    {
        editorState = ENTITY_EDIT;
        // std::cout << "2\n";
    }    
    if(ImGui::IsKeyPressed(ImGuiKey_R))
        editorState = ROOM_SIZE_EDIT;
}