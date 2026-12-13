# include "gfx.h"
# include "core/game.h"
# include "editor/editor.h"

void Graphics::getRendererFrom(const Window& window)
{
    ren = window.getRenderer();

    displayBuffer = SDL_CreateTexture(ren,
                    SDL_PIXELFORMAT_ABGR8888,
                    SDL_TEXTUREACCESS_TARGET,
                    DISPLAY_WIDTH, DISPLAY_HEIGHT);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    (void) io;
    ImGui::StyleColorsDark();
    ImGui_ImplSDL2_InitForSDLRenderer(window.getWindow(), window.getRenderer());
    ImGui_ImplSDLRenderer2_Init(window.getRenderer());
}

void Graphics::setBufferAsScreen()
{
    SDL_SetRenderTarget(ren, displayBuffer);
}

void Graphics::clearScreen()
{
    SDL_SetRenderDrawColor(ren, 244, 244, 244, 255);
    SDL_RenderClear(ren);
}
// game
void Graphics::copyBufferToRenderer()
{
    SDL_SetRenderTarget(ren, nullptr);

    SDL_RenderCopy(ren, displayBuffer, nullptr, &windowRect); // copies display buffer to renderer
}

void Graphics::readyScreenForGui()
{
    ImGui_ImplSDLRenderer2_NewFrame(); // NOTE!!: this line makes the imgui render region the size of the last sdl render target
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();
}

void Graphics::setDrawTarget(SDL_Texture* target)
{
    // USE THIS METHOD TO CHANGE TARGETS TO DRAW ON DIFFERENT TEXTURES FOR THE EDITOR
    // Example: texture for a level viewer scene, for tile selector, entity selector, etc

    SDL_SetRenderTarget(ren, target); // to draw on the scene
    SDL_SetRenderDrawColor(ren, 50, 50, 50, 255);
    SDL_RenderClear(ren);
}

// editor
void Graphics::showGui()
{
    SDL_SetRenderTarget(ren, nullptr);

    ImGui::Render();
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), ren);
}

void Graphics::showScreen()
{
    SDL_RenderPresent(ren);
}


// draw methods


void Graphics::setColor(int r, int g, int b, int a)
{
    SDL_SetRenderDrawColor(ren, r, g, b, a);
}

void Graphics::setColor(int r, int g, int b)
{
    setColor(r, g, b, 255);
}


// shapes

void Graphics::drawPoint(int x, int y)
{
    SDL_RenderDrawPoint(ren, x, y);
}

void Graphics::drawPoint(Vector2 p)
{
    drawPoint(p.x, p.y);
}

void Graphics::drawLine(int x1, int y1, int x2, int y2)
{
    SDL_RenderDrawLine(ren, x1, y1, x2, y2);
}

void Graphics::drawLine(Vector2 p1, Vector2 p2)
{
    SDL_RenderDrawLine(ren, p1.x, p1.y, p2.x, p2.y);
}

void Graphics::drawRect(int x, int y, int w, int h)
{
    SDL_Rect rect = {x, y, w, h};
    
    SDL_RenderDrawRect(ren, &rect);
}

void Graphics::fillRect(int x, int y, int w, int h)
{
    SDL_Rect rect = {x, y, w, h};
    
    SDL_RenderFillRect(ren, &rect);
}