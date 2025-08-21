//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: shape shifting
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

typedef struct {
    float x, y;              // position
    float width, height;     // dimensions
    float velocityY;         // vertical velocity for the falling effect
    float gravity;           // gravity effect
    float drag;              // drag effect
    float shapeChangeSpeed;  // speed of shape shifting
    bool isCircle;           // boolean to check shape
} Shape;

void initializeShape(Shape *shape) {
    shape->x = WINDOW_WIDTH / 2;
    shape->y = 50; // Start above the window
    shape->width = 50;
    shape->height = 50;
    shape->velocityY = 0;
    shape->gravity = 0.5;
    shape->drag = 0.99;
    shape->shapeChangeSpeed = 0.02;
    shape->isCircle = false;
}

void updateShape(Shape *shape) {
    shape->velocityY += shape->gravity;
    shape->y += shape->velocityY;

    // Shape shifting
    if (shape->isCircle) {
        shape->width += shape->shapeChangeSpeed;
        shape->height += shape->shapeChangeSpeed;
    } else {
        shape->width -= shape->shapeChangeSpeed;
        shape->height -= shape->shapeChangeSpeed;
    }
    
    // Bounce when it hits the bottom
    if (shape->y > WINDOW_HEIGHT - shape->height) {
        shape->y = WINDOW_HEIGHT - shape->height; // reset position to the bottom
        shape->velocityY = -shape->velocityY * shape->drag; // bounce
        shape->isCircle = !shape->isCircle; // change shape on bounce
    }

    // Prevent too much shrinking
    if(shape->width < 20) {
        shape->isCircle = !shape->isCircle; // change back to circle if too small
        shape->width = 20;
        shape->height = 20;
    }
}

void drawShape(SDL_Renderer *renderer, Shape *shape) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    
    if (shape->isCircle) {
        int radius = shape->width / 2;
        for (int y = -radius; y <= radius; y++) {
            for (int x = -radius; x <= radius; x++) {
                if (x * x + y * y <= radius * radius) {
                    SDL_RenderDrawPoint(renderer, (int)(shape->x + x), (int)(shape->y + y));
                }
            }
        }
    } else {
        SDL_Rect rect = { (int)shape->x, (int)shape->y, (int)shape->width, (int)shape->height };
        SDL_RenderFillRect(renderer, &rect);
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Shape Shifting Physics Simulation", 
        SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

    if (!window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return -1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Shape shape;
    initializeShape(&shape);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        updateShape(&shape);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        drawShape(renderer, &shape);
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // Frame rate control
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}