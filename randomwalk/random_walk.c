#include <SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 900
#define HEIGHT 600

int main(int argc, char *argv[])
{
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        return 1;
    }

    // Create Window and Renderer
    SDL_Window *pwindow = SDL_CreateWindow("Random Walk", 
                                          SDL_WINDOWPOS_CENTERED, 
                                          SDL_WINDOWPOS_CENTERED, 
                                          WIDTH, HEIGHT, 0);
    
                                         
    SDL_Renderer *renderer = SDL_CreateRenderer(pwindow, -1, SDL_RENDERER_ACCELERATED);

    if (!pwindow || !renderer) {
        printf("Error: %s\n", SDL_GetError());
        return 1;
    }

    // ON macOS: You MUST handle events for the window to actually appear and stay open
    int app_running = 1;
    SDL_Event event;
    Uint32 start_time = SDL_GetTicks();
    while (app_running) {
        // 1. Check for events (this tells macOS the app is alive)
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                app_running = 0;
            }
        }
        // 2. Clear the screen (Black)
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        SDL_Rect rect = (SDL_Rect) {50,50,50,50};
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White
        SDL_RenderFillRect(renderer, &rect);
        SDL_RenderPresent(renderer);

    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(pwindow);
    SDL_Quit();

    return 0;
}