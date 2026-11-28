#include <stdio.h>
#include <SDL3/SDL.h>

void draw_circle(SDL_Renderer* renderer, float xc, float yc, int r) {
    float x = 0;
    float y = r;
    int P = 1 - r;

    while (x <= y) {
        SDL_RenderPoint(renderer, x + xc, y + yc);
        SDL_RenderPoint(renderer, -x + xc, y + yc);
        SDL_RenderPoint(renderer, x + xc, -y + yc);
        SDL_RenderPoint(renderer, -x + xc, -y + yc);
        SDL_RenderPoint(renderer, y + xc, x + yc);
        SDL_RenderPoint(renderer, -y + xc, x + yc);
        SDL_RenderPoint(renderer, y + xc, -x + yc);
        SDL_RenderPoint(renderer, -y + xc, -x + yc);

        if (P < 0) {
            P += 2*x + 3;
        } else {
            y--;
            P += 2 * x - 2 * y + 5;
        }

        x++;
    }
}