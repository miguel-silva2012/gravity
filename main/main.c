#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_video.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>

#include <math.h>

#include "drawcircle.c"
#include "structs.c"
#include "macros.c"

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;

double F, dx, dy, d;

object a = {
    320, 240, 1000, 0, 0, 
};

object b = {
    480, 340, 250, 0, 0,
};

void atract(object *a, object *b) {
    dx = fabs(a->x - b->x);

    dy = fabs(a->y - b->y);

    d = sqrt(dx * dx + dy * dy);
    
    F = G * ((a->mass * b->mass) / d * d);

    F *= pow(10, 3);

    SDL_Log("F: %.10f, dx: %f, dy: %f, d: %f", F, dx, dy, d);
}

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
    atract(&a, &b);

    b.spy = F;
    b.spx = F;

    b.y -= b.spy;
    b.x -= b.spx;

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    
    draw_circle(renderer, (float)a.x, (float)a.y, 10);

    draw_circle(renderer, (float)b.x, (float)b.y, 10);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}   

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    
}
