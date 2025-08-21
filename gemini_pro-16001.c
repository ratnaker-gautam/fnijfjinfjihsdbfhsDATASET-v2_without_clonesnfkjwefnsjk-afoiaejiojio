//GEMINI-pro DATASET v1.0 Category: Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Entity types
#define PLAYER 'P'
#define ENEMY 'E'
#define WALL '#'
#define EMPTY ' '

// Game state
struct game_state {
    char grid[HEIGHT][WIDTH];
    int player_x, player_y;
    int enemy_x, enemy_y;
    int score;
};

// Function prototypes
void init_game(struct game_state *state);
void print_grid(struct game_state *state);
void move_player(struct game_state *state, int dx, int dy);
void move_enemy(struct game_state *state);
int check_collision(struct game_state *state);
void update_score(struct game_state *state);

int main() {
    struct game_state state;

    srand(time(NULL)); // Initialize random number generator

    init_game(&state);

    while (1) {
        print_grid(&state);

        // Handle player input
        char input = getchar();
        switch (input) {
            case 'w':
                move_player(&state, 0, -1);
                break;
            case 's':
                move_player(&state, 0, 1);
                break;
            case 'a':
                move_player(&state, -1, 0);
                break;
            case 'd':
                move_player(&state, 1, 0);
                break;
            case 'q':
                exit(0);
        }

        // Move enemy
        move_enemy(&state);

        // Check for collision
        int collision = check_collision(&state);
        if (collision == 1) {
            printf("Game over!\n");
            exit(0);
        } else if (collision == 2) {
            update_score(&state);
        }
    }

    return 0;
}

void init_game(struct game_state *state) {
    // Initialize grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                state->grid[i][j] = WALL;
            } else {
                state->grid[i][j] = EMPTY;
            }
        }
    }

    // Place player
    state->player_x = WIDTH / 2;
    state->player_y = HEIGHT / 2;
    state->grid[state->player_y][state->player_x] = PLAYER;

    // Place enemy
    state->enemy_x = rand() % (WIDTH - 2) + 1;
    state->enemy_y = rand() % (HEIGHT - 2) + 1;
    state->grid[state->enemy_y][state->enemy_x] = ENEMY;

    // Initialize score
    state->score = 0;
}

void print_grid(struct game_state *state) {
    // Clear screen
    printf("\033[2J");

    // Print grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", state->grid[i][j]);
        }
        printf("\n");
    }

    // Print score
    printf("Score: %d\n", state->score);
}

void move_player(struct game_state *state, int dx, int dy) {
    // Check if move is valid
    if (state->grid[state->player_y + dy][state->player_x + dx] != WALL) {
        // Move player
        state->grid[state->player_y][state->player_x] = EMPTY;
        state->player_x += dx;
        state->player_y += dy;
        state->grid[state->player_y][state->player_x] = PLAYER;
    }
}

void move_enemy(struct game_state *state) {
    // Choose a random direction
    int dx = rand() % 3 - 1;
    int dy = rand() % 3 - 1;

    // Check if move is valid
    if (state->grid[state->enemy_y + dy][state->enemy_x + dx] != WALL) {
        // Move enemy
        state->grid[state->enemy_y][state->enemy_x] = EMPTY;
        state->enemy_x += dx;
        state->enemy_y += dy;
        state->grid[state->enemy_y][state->enemy_x] = ENEMY;
    }
}

int check_collision(struct game_state *state) {
    // Check if player and enemy are at the same position
    if (state->player_x == state->enemy_x && state->player_y == state->enemy_y) {
        return 1; // Collision with enemy
    }

    // Check if player moved into a wall
    if (state->grid[state->player_y][state->player_x] == WALL) {
        return 1; // Collision with wall
    }

    // Check if player collected a coin
    if (state->grid[state->player_y][state->player_x] == 'C') {
        return 2; // Collision with coin
    }

    return 0; // No collision
}

void update_score(struct game_state *state) {
    // Increment score
    state->score++;

    // Place a new coin at a random location
    int coin_x = rand() % (WIDTH - 2) + 1;
    int coin_y = rand() % (HEIGHT - 2) + 1;
    state->grid[coin_y][coin_x] = 'C';
}