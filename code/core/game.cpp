# include "game.h"
# include "window.h"
# include "inputs.h"
# include "gfx/gfx.h"
# include "gfx/sprite.h"
# include "utils/time.h"
# include "world/room.h"
# include "entities/player.h"
# include "editor/editor.h"

# include <iostream>
# include <math.h>


// GAME PROGRAM LOOP

void Game::start()
{
    running = true;
}

void Game::run()
{
    init();

    int fps = 60;
    float now, lastTime = Timer::getMilliTime();
    float timePerTicks = 1000.0f / fps; // in milliseconds
    float timePassed, delta = 0;
    int frameRate = 0, frames = 0;

    while(running)
    {
        Input::pollEvents();
        
        now = Timer::getMilliTime();
        timePassed = now - lastTime;
        frameRate += timePassed;
        delta += timePassed / timePerTicks;  // number of frames available to occur
        lastTime = now;

        if(delta >= 1)
        {
            update();
            render();

            delta--;
            frames++;
        }

        if(frameRate >= 1000)
        {
            std::cout << frames << " frames" << std::endl;
            frames = 0;
            frameRate = 0;
        }
    }
}

void Game::stop()
{
    Game::running = false;
}

// 

// GAME METHODS

SpriteSheet ss;

// Room room;

void Game::init()
{
    window = new Window(DISPLAY_WIDTH * scale, DISPLAY_HEIGHT * scale);

    Graphics::getRendererFrom(*window);

    Editor::init(Graphics::ren);

    // Player* p = room.createEntity(Player()); // NOTE: this line is ok, Player* p deletes after scope,
        // and createEntity() adds a new Player in heap, so it stays beyond scope
}


void Game::update()
{
    if(mode == Mode::GAME)
    {
        if(RoomManager::currentRoom != nullptr)
            RoomManager::currentRoom->update();
    }

    if(Input::pressingKey(KeyCode::keyTab))
        mode == Mode::EDITOR ? mode = Mode::GAME : mode = Mode::EDITOR;
}

void Game::render()
{
    Graphics::setBufferAsScreen();
    Graphics::clearScreen();

    // Game Drawings

    if(RoomManager::currentRoom != nullptr)
        RoomManager::currentRoom->render();
    
    //

    Graphics::copyBufferToRenderer();
    Graphics::readyScreenForGui();
    

    // Draw GUI (For Editor)

    if(mode == Mode::EDITOR)
        Editor::displayEditor();

    //


    Graphics::showGui();
    Graphics::showScreen();
}