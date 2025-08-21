//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: energetic
#include <SDL2/SDL.h>
#include <stdio.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define BALL_RADIUS 20
#define GRAVITY 0.5
#define BOUNCE_DAMPING 0.7

typedef struct {
    float x, y;       // Position of the ball
    float vx, vy;     // Velocity of the ball
} Ball;

void initialize_ball(Ball* ball) {
    ball->x = WINDOW_WIDTH / 2;
    ball->y = WINDOW_HEIGHT / 2;
    ball->vx = (rand() % 15) - 7; // Random initial horizontal velocity
    ball->vy = 0;                  // Start with no vertical velocity
}

void update_ball(Ball* ball) {
    ball->vy += GRAVITY; // Apply gravity to the vertical velocity
    ball->x += ball->vx; // Update horizontal position
    ball->y += ball->vy; // Update vertical position

    // Bounce off the bottom of the window
    if (ball->y >= WINDOW_HEIGHT - BALL_RADIUS) {
        ball->y = WINDOW_HEIGHT - BALL_RADIUS; // Reset position
        ball->vy = -ball->vy * BOUNCE_DAMPING; // Reverse velocity and reduce it
    }

    // Bounce off the sides
    if (ball->x <= BALL_RADIUS || ball->x >= WINDOW_WIDTH - BALL_RADIUS) {
        ball->vx = -ball->vx; // Reverse horizontal velocity
        if (ball->x <= BALL_RADIUS) ball->x = BALL_RADIUS; // Correct position
        if (ball->x >= WINDOW_WIDTH - BALL_RADIUS) ball->x = WINDOW_WIDTH - BALL_RADIUS; // Correct position
    }
}

void render_ball(SDL_Renderer* renderer, Ball* ball) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Red color for the ball
    for (int w = 0; w < BALL_RADIUS * 2; w++) {
        for (int h = 0; h < BALL_RADIUS * 2; h++) {
            int dx = BALL_RADIUS - w; // horizontal offset
            int dy = BALL_RADIUS - h; // vertical offset
            if ((dx * dx + dy * dy) <= (BALL_RADIUS * BALL_RADIUS)) {
                SDL_RenderDrawPoint(renderer, ball->x + dx, ball->y + dy);
            }
        }
    }
}

int main() {
    SDL_Window* window;
    SDL_Renderer* renderer;
    Ball ball;

    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return -1;
    }

    window = SDL_CreateWindow("Bouncing Ball Simulation", SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    initialize_ball(&ball); // Set up the ball properties

    SDL_Event event;
    int running = 1;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0; // Exit the loop on quit event
            }
        }

        update_ball(&ball); // Update ball's position and velocity

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Clear the screen with white
        SDL_RenderClear(renderer);
        render_ball(renderer, &ball); // Draw the ball
        SDL_RenderPresent(renderer); // Update the screen
        SDL_Delay(16); // Delay for approximately 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit(); // Clean up SDL
    return 0;
}