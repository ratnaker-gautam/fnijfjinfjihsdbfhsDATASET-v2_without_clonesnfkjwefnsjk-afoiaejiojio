//GEMINI-pro DATASET v1.0 Category: Space Invaders Game Clone ; Style: detailed
#include <stdlib.h>
#include <stdio.h>
#include <termios.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define SHIP_WIDTH 3
#define SHIP_HEIGHT 1

#define BULLET_WIDTH 1
#define BULLET_HEIGHT 2

#define INVADER_WIDTH 4
#define INVADER_HEIGHT 2

#define MAX_INVADERS 100

struct ship {
    int x;
    int y;
};

struct bullet {
    int x;
    int y;
};

struct invader {
    int x;
    int y;
};

struct game_state {
    struct ship ship;
    struct bullet bullets[10];
    struct invader invaders[MAX_INVADERS];
    int num_invaders;
    int score;
};

void init_game_state(struct game_state *state) {
    state->ship.x = WIDTH / 2;
    state->ship.y = HEIGHT - 1;
    state->num_invaders = 0;
    state->score = 0;
}

void draw_game_state(struct game_state *state) {
    printf("\033[2J"); // Clear the screen
    printf("\033[H"); // Move the cursor to the home position

    // Draw the ship
    for (int i = 0; i < SHIP_WIDTH; i++) {
        for (int j = 0; j < SHIP_HEIGHT; j++) {
            printf(" ");
        }
        printf("\n");
    }

    // Draw the bullets
    for (int i = 0; i < 10; i++) {
        struct bullet bullet = state->bullets[i];
        if (bullet.x >= 0 && bullet.x < WIDTH && bullet.y >= 0 && bullet.y < HEIGHT) {
            printf("\033[%d;%dH*", bullet.y + 1, bullet.x + 1);
        }
    }

    // Draw the invaders
    for (int i = 0; i < state->num_invaders; i++) {
        struct invader invader = state->invaders[i];
        if (invader.x >= 0 && invader.x < WIDTH && invader.y >= 0 && invader.y < HEIGHT) {
            printf("\033[%d;%dH[]", invader.y + 1, invader.x + 1);
        }
    }

    // Draw the score
    printf("\033[%d;%dHScore: %d", HEIGHT + 1, 1, state->score);
}

void move_ship(struct game_state *state, int direction) {
    state->ship.x += direction;
    if (state->ship.x < 0) {
        state->ship.x = 0;
    } else if (state->ship.x >= WIDTH - SHIP_WIDTH) {
        state->ship.x = WIDTH - SHIP_WIDTH - 1;
    }
}

void fire_bullet(struct game_state *state) {
    for (int i = 0; i < 10; i++) {
        struct bullet *bullet = &state->bullets[i];
        if (bullet->x < 0) {
            bullet->x = state->ship.x + SHIP_WIDTH / 2;
            bullet->y = state->ship.y - 1;
            break;
        }
    }
}

void move_bullets(struct game_state *state) {
    for (int i = 0; i < 10; i++) {
        struct bullet *bullet = &state->bullets[i];
        if (bullet->x >= 0) {
            bullet->y--;
            if (bullet->y < 0) {
                bullet->x = -1;
            }
        }
    }
}

void move_invaders(struct game_state *state) {
    for (int i = 0; i < state->num_invaders; i++) {
        struct invader *invader = &state->invaders[i];
        if (invader->x >= 0) {
            invader->x += 1;
            if (invader->x >= WIDTH - INVADER_WIDTH) {
                invader->x = WIDTH - INVADER_WIDTH - 1;
                invader->y++;
            }
        }
    }
}

void check_collisions(struct game_state *state) {
    // Check for collisions between bullets and invaders
    for (int i = 0; i < 10; i++) {
        struct bullet *bullet = &state->bullets[i];
        if (bullet->x >= 0) {
            for (int j = 0; j < state->num_invaders; j++) {
                struct invader *invader = &state->invaders[j];
                if (invader->x >= 0 && bullet->y >= invader->y - INVADER_HEIGHT && bullet->y <= invader->y + INVADER_HEIGHT && bullet->x >= invader->x && bullet->x <= invader->x + INVADER_WIDTH) {
                    bullet->x = -1;
                    invader->x = -1;
                    state->score += 100;
                }
            }
        }
    }

    // Check for collisions between invaders and the ship
    for (int i = 0; i < state->num_invaders; i++) {
        struct invader *invader = &state->invaders[i];
        if (invader->x >= 0 && invader->x + INVADER_WIDTH >= state->ship.x && invader->x <= state->ship.x + SHIP_WIDTH && invader->y + INVADER_HEIGHT >= state->ship.y) {
            state->ship.x = -1;
        }
    }
}

int main() {
    // Initialize the game state
    struct game_state state;
    init_game_state(&state);

    // Create a new terminal window
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);

    // Main game loop
    while (state.ship.x >= 0) {
        // Draw the game state
        draw_game_state(&state);

        // Get input from the user
        char c = getchar();

        // Move the ship
        switch (c) {
            case 'a':
                move_ship(&state, -1);
                break;
            case 'd':
                move_ship(&state, 1);
                break;
            case 'w':
                fire_bullet(&state);
                break;
        }

        // Move the bullets
        move_bullets(&state);

        // Move the invaders
        move_invaders(&state);

        // Check for collisions
        check_collisions(&state);
    }

    // Restore the old terminal settings
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);

    // Print the final score
    printf("\033[%d;%dHGame over! Score: %d", HEIGHT + 1, 1, state.score);

    return 0;
}