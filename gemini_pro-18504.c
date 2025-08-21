//GEMINI-pro DATASET v1.0 Category: Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
} Coordinate;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    Coordinate position;
    Direction direction;
} Player;

typedef struct {
    Coordinate position;
    int size;
} Food;

typedef struct {
    Player player;
    Food food;
    int width;
    int height;
} GameState;

void initGameState(GameState* gameState, int width, int height) {
    gameState->width = width;
    gameState->height = height;
    gameState->player.position.x = width / 2;
    gameState->player.position.y = height / 2;
    gameState->player.direction = RIGHT;
    gameState->food.position.x = rand() % width;
    gameState->food.position.y = rand() % height;
    gameState->food.size = 1;
}

void drawGameState(GameState* gameState) {
    for (int y = 0; y < gameState->height; y++) {
        for (int x = 0; x < gameState->width; x++) {
            if (gameState->player.position.x == x && gameState->player.position.y == y) {
                printf("P");
            } else if (gameState->food.position.x == x && gameState->food.position.y == y) {
                printf("F");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void updateGameState(GameState* gameState) {
    switch (gameState->player.direction) {
        case UP:
            gameState->player.position.y--;
            break;
        case DOWN:
            gameState->player.position.y++;
            break;
        case LEFT:
            gameState->player.position.x--;
            break;
        case RIGHT:
            gameState->player.position.x++;
            break;
    }

    if (gameState->player.position.x < 0) {
        gameState->player.position.x = gameState->width - 1;
    } else if (gameState->player.position.x >= gameState->width) {
        gameState->player.position.x = 0;
    }

    if (gameState->player.position.y < 0) {
        gameState->player.position.y = gameState->height - 1;
    } else if (gameState->player.position.y >= gameState->height) {
        gameState->player.position.y = 0;
    }

    if (gameState->player.position.x == gameState->food.position.x && gameState->player.position.y == gameState->food.position.y) {
        gameState->food.position.x = rand() % gameState->width;
        gameState->food.position.y = rand() % gameState->height;
        gameState->food.size++;
    }
}

int main() {
    srand(time(NULL));

    GameState gameState;
    initGameState(&gameState, 20, 20);

    while (1) {
        drawGameState(&gameState);

        char input = getchar();
        switch (input) {
            case 'w':
                gameState.player.direction = UP;
                break;
            case 's':
                gameState.player.direction = DOWN;
                break;
            case 'a':
                gameState.player.direction = LEFT;
                break;
            case 'd':
                gameState.player.direction = RIGHT;
                break;
            case 'q':
                return 0;
        }

        updateGameState(&gameState);
    }

    return 0;
}