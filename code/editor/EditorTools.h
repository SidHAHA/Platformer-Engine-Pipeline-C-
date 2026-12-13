# ifndef EDITORTOOL_H
# define EDITORTOOL_H


namespace EditorTools
{
    enum SceneEditorState
    {
        TILE_EDIT, // P (Pencil)
        ENTITY_EDIT, // E
        ROOM_SIZE_EDIT // R
    };
    
    inline SceneEditorState editorState = TILE_EDIT;
    
    void inputEditorState();
}


# endif