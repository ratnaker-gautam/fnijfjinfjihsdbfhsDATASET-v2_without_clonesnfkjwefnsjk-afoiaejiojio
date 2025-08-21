//Falcon2-11B DATASET v1.0 Category: Pac-Man Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int dir;
} Pos;

typedef struct {
    Pos pacman;
    Pos food;
} GameState;

GameState initGameState() {
    GameState state;
    srand(time(NULL));
    state.pacman.x = rand() % WIDTH;
    state.pacman.y = rand() % HEIGHT;
    state.food.x = rand() % WIDTH;
    state.food.y = rand() % HEIGHT;
    state.pacman.dx = 0;
    state.pacman.dy = 0;
    state.pacman.dir = 0;
    return state;
}

int isPacmanInFood(GameState state) {
    if (state.pacman.x == state.food.x && state.pacman.y == state.food.y) {
        return 1;
    }
    return 0;
}

void movePacman(GameState state) {
    state.pacman.x += state.pacman.dx;
    state.pacman.y += state.pacman.dy;
}

void moveFood(GameState state) {
    state.food.x += state.food.dx;
    state.food.y += state.food.dy;
}

int main() {
    GameState state = initGameState();
    int numMoves = 0;

    while (1) {
        printf("\033[H\033[J");
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                if (state.pacman.x == j && state.pacman.y == i) {
                    printf("@");
                } else if (state.food.x == j && state.food.y == i) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("MOVES: %d\n", numMoves);
        if (isPacmanInFood(state)) {
            printf("GAME OVER\n");
            break;
        }
        movePacman(state);
        moveFood(state);
        numMoves++;
    }

    return 0;
}