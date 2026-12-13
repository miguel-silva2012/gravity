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

object a = {
    320, 240, 1000, 0, 0, 0, 0
};

object b = {
    320, 340, 250, 0, 0, 0, 0
};

void atract(object *a, object *b) {
    double dx = a->x - b->x;

    double dy = a->y - b->y;
    
    if (dx == 0) {
        dx = 1;
    }

    if (dy == 0) {
        dy = 1;
    }

    double Fx = (G * a->mass * b->mass) / (dx * dx);
    double Fy = (G * a->mass * b->mass) / (dy * dy);

    Fx *= pow(10, 2);
    Fy *= pow(10, 2);

    SDL_Log("Fx: %.10f, Fy: %f, dy: %f, dx: %f", Fx, Fy, dy, dx);

    b->acy = Fy / b->mass;
    b->acx = Fx / b->mass;

    b->spy += b->acy;
    b->spx += b->acx;    

    b->y -= b->spy;
    b->x -= b->spx;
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

    SDL_SetRenderDrawColor(renderer, 0, 0, 0, SDL_ALPHA_OPAQUE);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);
    
    draw_circle(renderer, (float)a.x, (float)a.y, 15);

    draw_circle(renderer, (float)b.x, (float)b.y, 10);

    SDL_RenderPresent(renderer);

    return SDL_APP_CONTINUE;
}   

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    
}
