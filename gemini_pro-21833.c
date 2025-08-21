//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Map dimensions
#define WIDTH 80
#define HEIGHT 25

// Tile types
#define FLOOR '.'
#define WALL '#'
#define PLAYER '@'
#define MONSTER 'M'
#define GOAL 'G'

// Player movement directions
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

// Game state
typedef struct {
    char map[HEIGHT][WIDTH];
    int player_x;
    int player_y;
    int monsters_remaining;
    int score;
} GameState;

// Function prototypes
void generate_map(GameState *state);
void print_map(GameState *state);
void move_player(GameState *state, int direction);
void move_monsters(GameState *state);
void check_collisions(GameState *state);
void play_game(GameState *state);

// Main function
int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Initialize the game state
    GameState state;
    state.player_x = 1;
    state.player_y = 1;
    state.monsters_remaining = 5;
    state.score = 0;

    // Generate the map
    generate_map(&state);

    // Play the game
    play_game(&state);

    return 0;
}

// Function to generate the map
void generate_map(GameState *state) {
    // Generate the floor
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            state->map[y][x] = FLOOR;
        }
    }

    // Generate the walls
    for (int y = 0; y < HEIGHT; y++) {
        state->map[y][0] = WALL;
        state->map[y][WIDTH - 1] = WALL;
    }
    for (int x = 0; x < WIDTH; x++) {
        state->map[0][x] = WALL;
        state->map[HEIGHT - 1][x] = WALL;
    }

    // Generate the player
    state->map[state->player_y][state->player_x] = PLAYER;

    // Generate the monsters
    for (int i = 0; i < state->monsters_remaining; i++) {
        int monster_x, monster_y;
        do {
            monster_x = rand() % (WIDTH - 2) + 1;
            monster_y = rand() % (HEIGHT - 2) + 1;
        } while (state->map[monster_y][monster_x] != FLOOR);
        state->map[monster_y][monster_x] = MONSTER;
    }

    // Generate the goal
    int goal_x, goal_y;
    do {
        goal_x = rand() % (WIDTH - 2) + 1;
        goal_y = rand() % (HEIGHT - 2) + 1;
    } while (state->map[goal_y][goal_x] != FLOOR);
    state->map[goal_y][goal_x] = GOAL;
}

// Function to print the map
void print_map(GameState *state) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", state->map[y][x]);
        }
        printf("\n");
    }
}

// Function to move the player
void move_player(GameState *state, int direction) {
    int new_x = state->player_x;
    int new_y = state->player_y;

    switch (direction) {
        case UP:
            new_y--;
            break;
        case DOWN:
            new_y++;
            break;
        case LEFT:
            new_x--;
            break;
        case RIGHT:
            new_x++;
            break;
    }

    // Check if the new position is valid
    if (state->map[new_y][new_x] == FLOOR || state->map[new_y][new_x] == GOAL) {
        // Move the player
        state->map[state->player_y][state->player_x] = FLOOR;
        state->player_x = new_x;
        state->player_y = new_y;
        state->map[state->player_y][state->player_x] = PLAYER;
    }
}

// Function to move the monsters
void move_monsters(GameState *state) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (state->map[y][x] == MONSTER) {
                // Get the list of possible moves
                int possible_moves[4];
                int num_possible_moves = 0;
                if (state->map[y - 1][x] == FLOOR) {
                    possible_moves[num_possible_moves++] = UP;
                }
                if (state->map[y + 1][x] == FLOOR) {
                    possible_moves[num_possible_moves++] = DOWN;
                }
                if (state->map[y][x - 1] == FLOOR) {
                    possible_moves[num_possible_moves++] = LEFT;
                }
                if (state->map[y][x + 1] == FLOOR) {
                    possible_moves[num_possible_moves++] = RIGHT;
                }

                // Choose a random move
                int move = possible_moves[rand() % num_possible_moves];

                // Move the monster
                state->map[y][x] = FLOOR;
                switch (move) {
                    case UP:
                        y--;
                        break;
                    case DOWN:
                        y++;
                        break;
                    case LEFT:
                        x--;
                        break;
                    case RIGHT:
                        x++;
                        break;
                }
                state->map[y][x] = MONSTER;
            }
        }
    }
}

// Function to check for collisions
void check_collisions(GameState *state) {
    // Check for collision with a monster
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (state->map[y][x] == MONSTER && state->map[state->player_y][state->player_x] == PLAYER) {
                // The player has been killed
                printf("You have been killed by a monster!\n");
                exit(0);
            }
        }
    }

    // Check for collision with the goal
    if (state->map[state->player_y][state->player_x] == GOAL) {
        // The player has won!
        printf("You have reached the goal!\n");
        exit(0);
    }
}

// Function to play the game
void play_game(GameState *state) {
    // Print the map
    print_map(state);

    // Get the player's input
    int direction = getchar();

    // Move the player
    move_player(state, direction);

    // Move the monsters
    move_monsters(state);

    // Check for collisions
    check_collisions(state);

    // Print the map
    print_map(state);

    // Play the game again
    play_game(state);
}