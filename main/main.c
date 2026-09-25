#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>

#include "drawcircle.c"
#include "structs.c"
#include "macros.c"

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;

struct object a = {
    320, 240, 1000, 0, 0, 0, 0
};

struct object b = {
    450, 240, 250, 0, -.1, 0, 0
};

// Está função inicia toda vez que o programa inicia
SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_SetAppMetadata("Gravity", "1.0", NULL);

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("Couldn't initialize SDL: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    if (!SDL_CreateWindowAndRenderer(NULL, 640, 480, SDL_WINDOW_ALWAYS_ON_TOP, &window, &renderer)) {
        SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_SetRenderLogicalPresentation(renderer, 640, 480, SDL_LOGICAL_PRESENTATION_LETTERBOX);

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    if (event->type == SDL_EVENT_QUIT) {
        return SDL_APP_SUCCESS;  
    }

    return SDL_APP_CONTINUE;  
}

// Essa função itera sobre cada frame de nosso programa
SDL_AppResult SDL_AppIterate(void *appstate) {

    double dx = a.x - b.x;

    double dy = a.y - b.y;

    double d = SDL_sqrt(SDL_pow(dx, 2) + SDL_pow(dy, 2));

    if (d == 0) {
        d = 1;
    }

    double F = G * ((a.mass * b.mass) / SDL_pow(d, 2));

    b.acx = F * SDL_pow(10, 6);

    if (b.x > a.x) {
        b.spx -= b.acx;
    } else {
        b.spx += b.acx;
    }
    
    b.x += b.spx;

    b.acy = F * SDL_pow(10, 6); 
    b.spy += b.acy;

    if (b.y > a.y) {
        b.spy -= b.acy;
    } else {
        b.spy += b.acy;
    }    

    b.y += b.spy;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    
    draw_circle(renderer, (int)a.x, (int)a.y, 10);

    draw_circle(renderer, (int)b.x, (int)b.y, 10);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}   

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    
}
