# include "editor.h"

void Editor::init(SDL_Renderer* ren)
{
    // ...
    SceneViewer::init(ren);

    TileSelector::init(ren);
    TileCreator::init(ren);

    EntitySelector::init(ren);
}

void Editor::displayEditor()
{
    ImGui::GetStyle().FramePadding = ImVec2(0, 0); // dont want padding at all

    SceneViewer::display();

    TileSelector:: display();
    
    if(TileCreator::windowOpen)
        TileCreator::display();

    EntitySelector::display();

    // std::cout << camX << " ," << camY << " / zoom: " << zoom << std::endl;
    
    // ImGui::End();
}