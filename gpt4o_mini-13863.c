//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Ada Lovelace
#include <SDL2/SDL.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100
#define BALL_SIZE 20

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, vx, vy;
} Ball;

void init_game(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 50;
    player->y = (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2;
    player->w = PADDLE_WIDTH;
    player->h = PADDLE_HEIGHT;

    ai->x = WINDOW_WIDTH - PADDLE_WIDTH - 50;
    ai->y = (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2;
    ai->w = PADDLE_WIDTH;
    ai->h = PADDLE_HEIGHT;

    ball->x = WINDOW_WIDTH / 2;
    ball->y = WINDOW_HEIGHT / 2;
    ball->vx = 5;  // Ball speed on x
    ball->vy = 5;  // Ball speed on y
}

void handle_input(Paddle *player) {
    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_UP] && player->y > 0) {
        player->y -= 10;
    }
    if (state[SDL_SCANCODE_DOWN] && player->y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
        player->y += 10;
    }
}

void update_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y -= 5; // Move up
    } else if (ball->y > ai->y + ai->h) {
        ai->y += 5; // Move down
    }
    // Boundary check for AI
    if (ai->y < 0) ai->y = 0;
    if (ai->y > WINDOW_HEIGHT - ai->h) ai->y = WINDOW_HEIGHT - ai->h;
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    // Ball collision with top and bottom
    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->vy = -ball->vy; // Reverse vertical direction
    }

    // Ball collision with paddles
    if ((ball->x <= player->x + player->w && ball->y + BALL_SIZE >= player->y && ball->y <= player->y + player->h) ||
        (ball->x + BALL_SIZE >= ai->x && ball->y + BALL_SIZE >= ai->y && ball->y <= ai->y + ai->h)) {
        ball->vx = -ball->vx; // Reverse horizontal direction
    }
}

void render(SDL_Renderer *renderer, Paddle *player, Paddle *ai, Ball *ball) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black background
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // White paddles and ball
    SDL_RenderFillRect(renderer, (SDL_Rect *) player);
    SDL_RenderFillRect(renderer, (SDL_Rect *) ai);

    SDL_Rect ball_rect = {ball->x, ball->y, BALL_SIZE, BALL_SIZE};
    SDL_RenderFillRect(renderer, &ball_rect);

    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle player, ai;
    Ball ball;
    init_game(&player, &ai, &ball);

    bool running = true;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        handle_input(&player);
        update_ai(&ai, &ball);
        update_ball(&ball, &player, &ai);
        render(renderer, &player, &ai, &ball);
        
        SDL_Delay(16); // Delay to limit frame rate
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}