//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: synchronous
#include <stdio.h>
#include <SDL2/SDL.h>

int main(int argc, char **argv) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Robot Control", 100, 100, 640, 480, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    SDL_Event event;

    SDL_Joystick *joystick = SDL_JoystickOpen(0);
    if (joystick == NULL) {
        printf("No joystick found\n");
        return 1;
    }

    SDL_Rect rect = { 0, 0, 640, 480 };
    SDL_RenderClear(renderer);
    SDL_RenderDrawRect(renderer, &rect);
    SDL_RenderPresent(renderer);

    while (SDL_WaitEvent(&event)!= 0) {
        switch (event.type) {
            case SDL_QUIT:
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                SDL_Quit();
                return 0;

            case SDL_JOYBUTTONDOWN:
                SDL_RenderDrawPoint(renderer, 320, 240);
                break;

            case SDL_JOYAXISMOTION:
                if (event.jaxis.axis == 0) {
                    if (event.jaxis.value > 0) {
                        printf("Moving right\n");
                    } else if (event.jaxis.value < 0) {
                        printf("Moving left\n");
                    }
                } else if (event.jaxis.axis == 1) {
                    if (event.jaxis.value > 0) {
                        printf("Moving up\n");
                    } else if (event.jaxis.value < 0) {
                        printf("Moving down\n");
                    }
                }
                break;

            default:
                break;
        }
    }

    return 0;
}