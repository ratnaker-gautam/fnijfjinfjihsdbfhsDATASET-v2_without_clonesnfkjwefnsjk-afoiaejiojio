//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 28
#define HEIGHT 31

enum Direction {UP, RIGHT, DOWN, LEFT};

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    bool alive;
    Position position;
    enum Direction direction;
} PacMan;

typedef struct {
    bool alive;
    Position position;
} Ghost;

typedef struct {
    char grid[HEIGHT][WIDTH];
    PacMan pacman;
    Ghost ghosts[4];
} GameState;

void printGameState(GameState* state) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (state->pacman.position.x == x && state->pacman.position.y == y) {
                printf("P");
            } else if (state->ghosts[0].alive && state->ghosts[0].position.x == x && state->ghosts[0].position.y == y) {
                printf("G");
            } else if (state->ghosts[1].alive && state->ghosts[1].position.x == x && state->ghosts[1].position.y == y) {
                printf("G");
            } else if (state->ghosts[2].alive && state->ghosts[2].position.x == x && state->ghosts[2].position.y == y) {
                printf("G");
            } else if (state->ghosts[3].alive && state->ghosts[3].position.x == x && state->ghosts[3].position.y == y) {
                printf("G");
            } else if (state->grid[y][x] == '#') {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void movePacMan(GameState* state, enum Direction direction) {
    switch (direction) {
        case UP:
            if (state->grid[state->pacman.position.y - 1][state->pacman.position.x] != '#') {
                state->pacman.position.y--;
            }
            break;
        case RIGHT:
            if (state->grid[state->pacman.position.y][state->pacman.position.x + 1] != '#') {
                state->pacman.position.x++;
            }
            break;
        case DOWN:
            if (state->grid[state->pacman.position.y + 1][state->pacman.position.x] != '#') {
                state->pacman.position.y++;
            }
            break;
        case LEFT:
            if (state->grid[state->pacman.position.y][state->pacman.position.x - 1] != '#') {
                state->pacman.position.x--;
            }
            break;
    }
}

void moveGhost(GameState* state, Ghost* ghost) {
    int dx = state->pacman.position.x - ghost->position.x;
    int dy = state->pacman.position.y - ghost->position.y;

    if (abs(dx) > abs(dy)) {
        if (dx > 0) {
            if (state->grid[ghost->position.y][ghost->position.x + 1] != '#') {
                ghost->position.x++;
            } else {
                ghost->position.y += (rand() % 3) - 1;
            }
        } else {
            if (state->grid[ghost->position.y][ghost->position.x - 1] != '#') {
                ghost->position.x--;
            } else {
                ghost->position.y += (rand() % 3) - 1;
            }
        }
    } else {
        if (dy > 0) {
            if (state->grid[ghost->position.y + 1][ghost->position.x] != '#') {
                ghost->position.y++;
            } else {
                ghost->position.x += (rand() % 3) - 1;
            }
        } else {
            if (state->grid[ghost->position.y - 1][ghost->position.x] != '#') {
                ghost->position.y--;
            } else {
                ghost->position.x += (rand() % 3) - 1;
            }
        }
    }
}

void checkCollisions(GameState* state) {
    for (int i = 0; i < 4; i++) {
        if (state->pacman.position.x == state->ghosts[i].position.x && state->pacman.position.y == state->ghosts[i].position.y) {
            state->pacman.alive = false;
        }
    }
}

int main() {
    srand(time(NULL));

    GameState state;

    // Initialize the grid
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                state.grid[y][x] = '#';
            } else {
                state.grid[y][x] = ' ';
            }
        }
    }

    // Initialize PacMan
    state.pacman.alive = true;
    state.pacman.position.x = 14;
    state.pacman.position.y = 15;
    state.pacman.direction = RIGHT;

    // Initialize the ghosts
    for (int i = 0; i < 4; i++) {
        state.ghosts[i].alive = true;
        state.ghosts[i].position.x = 14;
        state.ghosts[i].position.y = 15;
    }

    // Main game loop
    while (state.pacman.alive) {
        // Get user input
        char input;
        scanf("%c", &input);

        // Update PacMan's direction
        switch (input) {
            case 'w':
                state.pacman.direction = UP;
                break;
            case 'd':
                state.pacman.direction = RIGHT;
                break;
            case 's':
                state.pacman.direction = DOWN;
                break;
            case 'a':
                state.pacman.direction = LEFT;
                break;
        }

        // Move PacMan
        movePacMan(&state, state.pacman.direction);

        // Move the ghosts
        for (int i = 0; i < 4; i++) {
            moveGhost(&state, &state.ghosts[i]);
        }

        // Check for collisions
        checkCollisions(&state);

        // Print the game state
        printGameState(&state);
    }

    // Game over
    printf("Game over!\n");

    return 0;
}