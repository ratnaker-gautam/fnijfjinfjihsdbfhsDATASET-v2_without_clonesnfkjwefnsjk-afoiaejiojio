//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 30
#define HEIGHT 20

// 👾 OMG! The Aliens 👽 are invading! 🛸
typedef struct {
    int x, y;
    int alive;
} Alien;

// 👾 WOW! This is the Spaceship 🚀!
typedef struct {
    int x, y;
    int lives;
} Spaceship;

// 👾 OH NO! The Bullets 💥 are flying!
typedef struct {
    int x, y;
    int active;
} Bullet;

// 👾 Gosh! The Game State 🚀
typedef struct {
    Alien aliens[HEIGHT][WIDTH];
    Spaceship spaceship;
    Bullet bullets[10];
    int score;
    int lives;
    int game_over;
} GameState;

// 👾 Initialize the Game State
void init_game_state(GameState* gs) {
    // 👾 Spawn the Aliens 👽
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            gs->aliens[y][x].x = x;
            gs->aliens[y][x].y = y;
            gs->aliens[y][x].alive = 1;
        }
    }

    // 👾 Position the Spaceship 🚀
    gs->spaceship.x = WIDTH / 2;
    gs->spaceship.y = HEIGHT - 2;
    gs->spaceship.lives = 3;

    // 👾 Initialize the Bullets 💥
    for (int i = 0; i < 10; i++) {
        gs->bullets[i].x = -1;
        gs->bullets[i].y = -1;
        gs->bullets[i].active = 0;
    }

    // 👾 Set the Game State
    gs->score = 0;
    gs->lives = 3;
    gs->game_over = 0;
}

// 👾 Display the Game State
void display_game_state(GameState* gs) {
    // 👾 Clear the Screen
    printf("\033[2J");

    // 👾 Draw the Aliens 👽
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (gs->aliens[y][x].alive) {
                printf("👽 ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }

    // 👾 Draw the Spaceship 🚀
    printf("🚀 ");

    // 👾 Draw the Bullets 💥
    for (int i = 0; i < 10; i++) {
        if (gs->bullets[i].active) {
            printf("💥 ");
        }
    }

    // 👾 Display the Score and Lives
    printf("\nScore: %d Lives: %d\n", gs->score, gs->lives);
}

// 👾 Handle Player Input
void handle_input(GameState* gs) {
    // 👾 Get Player Input
    char input = getchar();

    // 👾 Move the Spaceship 🚀
    switch (input) {
        case 'a':
            gs->spaceship.x--;
            break;
        case 'd':
            gs->spaceship.x++;
            break;
        case 'w':
            gs->spaceship.y--;
            break;
        case 's':
            gs->spaceship.y++;
            break;
        case ' ':
            // 👾 Fire a Bullet 💥
            for (int i = 0; i < 10; i++) {
                if (!gs->bullets[i].active) {
                    gs->bullets[i].x = gs->spaceship.x;
                    gs->bullets[i].y = gs->spaceship.y - 1;
                    gs->bullets[i].active = 1;
                    break;
                }
            }
            break;
    }
}

// 👾 Update the Game State
void update_game_state(GameState* gs) {
    // 👾 Move the Aliens 👽
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (gs->aliens[y][x].alive) {
                gs->aliens[y][x].x += (rand() % 3) - 1;
                gs->aliens[y][x].y += 1;

                // 👾 Check for Collision with the Spaceship 🚀
                if (gs->aliens[y][x].x == gs->spaceship.x &&
                    gs->aliens[y][x].y == gs->spaceship.y) {
                    gs->lives--;
                    gs->aliens[y][x].alive = 0;
                }
            }
        }
    }

    // 👾 Move the Bullets 💥
    for (int i = 0; i < 10; i++) {
        if (gs->bullets[i].active) {
            gs->bullets[i].y--;

            // 👾 Check for Collision with the Aliens 👽
            for (int y = 0; y < HEIGHT; y++) {
                for (int x = 0; x < WIDTH; x++) {
                    if (gs->aliens[y][x].alive &&
                        gs->bullets[i].x == gs->aliens[y][x].x &&
                        gs->bullets[i].y == gs->aliens[y][x].y) {
                        gs->score++;
                        gs->aliens[y][x].alive = 0;
                        gs->bullets[i].active = 0;
                    }
                }
            }
        }
    }

    // 👾 Check for Game Over
    if (gs->lives <= 0) {
        gs->game_over = 1;
    }
}

// 👾 Main Game Loop
int main() {
    // 👾 Initialize the Game State
    GameState gs;
    init_game_state(&gs);

    // 👾 Game Loop
    while (!gs.game_over) {
        // 👾 Handle Player Input
        handle_input(&gs);

        // 👾 Update the Game State
        update_game_state(&gs);

        // 👾 Display the Game State
        display_game_state(&gs);
    }

    // 👾 Game Over
    printf("Game Over! Score: %d\n", gs.score);

    return 0;
}