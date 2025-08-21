//GEMINI-pro DATASET v1.0 Category: Fractal Generation ; Style: Cryptic
#include<stdlib.h>
#include<stdint.h>
#include<stdbool.h>
#include<complex.h>
#include<SDL2/SDL.h>
#include<stdio.h>

#define WIDTH 800
#define HEIGHT 600

int main(){
    Uint32 *pixels = malloc(WIDTH*HEIGHT*sizeof*pixels);
    double cx = -0.5f, cy = 0.0f, zoom = 1.0f;
    bool toggle = false;
    int maxIterations = 256;
    SDL_Window *window = SDL_CreateWindow("Mandelbrot", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_TARGETTEXTURE);
    SDL_Event event;

    while(true){
        SDL_PollEvent(&event);

        switch(event.type){
            case SDL_QUIT:
                goto cleanup;
            case SDL_KEYDOWN:
                switch(event.key.keysym.sym){
                    case SDLK_ESCAPE:       goto cleanup;
                    case SDLK_RIGHT:       cx += zoom * 0.03; break;
                    case SDLK_LEFT:        cx -= zoom * 0.03; break;
                    case SDLK_UP:         cy -= zoom * 0.03; break;
                    case SDLK_DOWN:        cy += zoom * 0.03; break;
                    case SDLK_EQUALS:      zoom *= 0.9;  break;
                    case SDLK_MINUS:       zoom *= 1.1;  break;
                    case SDLK_SPACE:       toggle = !toggle;  break;
                }
                break;
        }

        double zx, zy;
        for(int x=0; x<WIDTH; x++){
            for(int y=0; y<HEIGHT; y++){
                zx = 1.5 * (x - WIDTH/2) / (0.5 * zoom * WIDTH) + cx;
                zy = (y - HEIGHT/2) / (0.5 * zoom * HEIGHT) + cy;
                double n;
                for(n=0; n < maxIterations && cabs(zx * zx + zy * zy) < 4; n++){
                    double temp = zx * zx - zy * zy + cx;
                    zy = 2.0 * zx * zy + cy;
                    zx = temp;
                }
                pixels[x+y*WIDTH] = n == maxIterations ? 0xff000000 : toggle ? 0xff008000 : 0xff0000ff;
            }
        }

        SDL_UpdateTexture(SDL_CreateTextureFromSurface(renderer, SDL_CreateRGBSurfaceFrom(pixels, WIDTH, HEIGHT, 32, WIDTH * 4, 0xff000000, 0x00ff0000, 0x0000ff00, 0x000000ff)), NULL, pixels, WIDTH*sizeof*pixels);
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, SDL_GetRenderTarget(renderer), NULL, NULL);
        SDL_RenderPresent(renderer);
    }

cleanup:
    free(pixels);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}