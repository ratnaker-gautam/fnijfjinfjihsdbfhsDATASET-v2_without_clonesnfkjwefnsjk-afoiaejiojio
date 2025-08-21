//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// enum for the different types of cells
enum cell_type {
    EMPTY,
    WALL,
    PLAYER,
    ENEMY
};

// struct for a cell
typedef struct cell {
    enum cell_type type;
    int x;
    int y;
} cell;

// struct for the game state
typedef struct game_state {
    cell grid[WIDTH][HEIGHT];
    int player_x;
    int player_y;
    int enemy_x;
    int enemy_y;
} game_state;

// function to initialize the game state
void init_game_state(game_state *state) {
    // initialize the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            state->grid[i][j].type = EMPTY;
        }
    }

    // place the player in the center of the grid
    state->player_x = WIDTH / 2;
    state->player_y = HEIGHT / 2;

    // place the enemy in a random location
    srand(time(NULL));
    state->enemy_x = rand() % WIDTH;
    state->enemy_y = rand() % HEIGHT;
}

// function to print the game state
void print_game_state(game_state *state) {
    // print the grid
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            switch (state->grid[i][j].type) {
                case EMPTY:
                    printf(" ");
                    break;
                case WALL:
                    printf("#");
                    break;
                case PLAYER:
                    printf("@");
                    break;
                case ENEMY:
                    printf("E");
                    break;
            }
        }
        printf("\n");
    }
}

// function to handle player input
void handle_input(game_state *state) {
    char input;
    scanf(" %c", &input);

    switch (input) {
        case 'w':
            // move the player up
            if (state->grid[state->player_x][state->player_y - 1].type != WALL) {
                state->grid[state->player_x][state->player_y].type = EMPTY;
                state->player_y--;
                state->grid[state->player_x][state->player_y].type = PLAYER;
            }
            break;
        case 's':
            // move the player down
            if (state->grid[state->player_x][state->player_y + 1].type != WALL) {
                state->grid[state->player_x][state->player_y].type = EMPTY;
                state->player_y++;
                state->grid[state->player_x][state->player_y].type = PLAYER;
            }
            break;
        case 'a':
            // move the player left
            if (state->grid[state->player_x - 1][state->player_y].type != WALL) {
                state->grid[state->player_x][state->player_y].type = EMPTY;
                state->player_x--;
                state->grid[state->player_x][state->player_y].type = PLAYER;
            }
            break;
        case 'd':
            // move the player right
            if (state->grid[state->player_x + 1][state->player_y].type != WALL) {
                state->grid[state->player_x][state->player_y].type = EMPTY;
                state->player_x++;
                state->grid[state->player_x][state->player_y].type = PLAYER;
            }
            break;
    }
}

// function to update the enemy's position
void update_enemy(game_state *state) {
    // if the enemy is next to the player, attack the player
    if (state->enemy_x == state->player_x && state->enemy_y == state->player_y - 1) {
        state->grid[state->player_x][state->player_y].type = EMPTY;
        printf("You have been killed by the enemy!\n");
        exit(0);
    } else if (state->enemy_x == state->player_x && state->enemy_y == state->player_y + 1) {
        state->grid[state->player_x][state->player_y].type = EMPTY;
        printf("You have been killed by the enemy!\n");
        exit(0);
    } else if (state->enemy_x == state->player_x - 1 && state->enemy_y == state->player_y) {
        state->grid[state->player_x][state->player_y].type = EMPTY;
        printf("You have been killed by the enemy!\n");
        exit(0);
    } else if (state->enemy_x == state->player_x + 1 && state->enemy_y == state->player_y) {
        state->grid[state->player_x][state->player_y].type = EMPTY;
        printf("You have been killed by the enemy!\n");
        exit(0);
    }

    // otherwise, move the enemy towards the player
    if (state->enemy_x < state->player_x) {
        if (state->grid[state->enemy_x + 1][state->enemy_y].type != WALL) {
            state->grid[state->enemy_x][state->enemy_y].type = EMPTY;
            state->enemy_x++;
            state->grid[state->enemy_x][state->enemy_y].type = ENEMY;
        }
    } else if (state->enemy_x > state->player_x) {
        if (state->grid[state->enemy_x - 1][state->enemy_y].type != WALL) {
            state->grid[state->enemy_x][state->enemy_y].type = EMPTY;
            state->enemy_x--;
            state->grid[state->enemy_x][state->enemy_y].type = ENEMY;
        }
    } else if (state->enemy_y < state->player_y) {
        if (state->grid[state->enemy_x][state->enemy_y + 1].type != WALL) {
            state->grid[state->enemy_x][state->enemy_y].type = EMPTY;
            state->enemy_y++;
            state->grid[state->enemy_x][state->enemy_y].type = ENEMY;
        }
    } else if (state->enemy_y > state->player_y) {
        if (state->grid[state->enemy_x][state->enemy_y - 1].type != WALL) {
            state->grid[state->enemy_x][state->enemy_y].type = EMPTY;
            state->enemy_y--;
            state->grid[state->enemy_x][state->enemy_y].type = ENEMY;
        }
    }
}

// function to check if the player has won
int check_win(game_state *state) {
    // if the player has reached the exit, they win
    if (state->grid[state->player_x][state->player_y].type == WALL) {
        return 1;
    } else {
        return 0;
    }
}

// main game loop
int main() {
    // initialize the game state
    game_state state;
    init_game_state(&state);

    // main game loop
    while (1) {
        // print the game state
        print_game_state(&state);

        // handle player input
        handle_input(&state);

        // update the enemy's position
        update_enemy(&state);

        // check if the player has won
        if (check_win(&state)) {
            printf("You have won!\n");
            exit(0);
        }
    }

    return 0;
}