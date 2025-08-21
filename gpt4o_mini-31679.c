//GPT-4o-mini DATASET v1.0 Category: Terminal Based Game ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAZE_SIZE 5
#define MAX_TURNS 10

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position playerPos;
    char maze[MAZE_SIZE][MAZE_SIZE];
    int turns;
    int scores;
} GameState;

void initializeMaze(GameState *game) {
    char tempMaze[MAZE_SIZE][MAZE_SIZE] = {
        {' ', ' ', ' ', '#', ' '},
        {'#', '#', ' ', '#', ' '},
        {' ', ' ', ' ', ' ', '#'},
        {' ', '#', '#', ' ', ' '},
        {' ', ' ', '#', ' ', ' '}
    };

    memcpy(game->maze, tempMaze, sizeof(tempMaze));
    game->playerPos.x = 0;
    game->playerPos.y = 0;
    game->turns = 0;
    game->scores = 0;
}

void displayMaze(GameState *game) {
    printf("Maze Layout:\n");
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            if (i == game->playerPos.x && j == game->playerPos.y) {
                printf("P ");
            } else {
                printf("%c ", game->maze[i][j]);
            }
        }
        printf("\n");
    }
    printf("Turn: %d | Score: %d\n", game->turns, game->scores);
}

int isValidMove(GameState *game, int x, int y) {
    return x >= 0 && x < MAZE_SIZE && y >= 0 && y < MAZE_SIZE && game->maze[x][y] != '#';
}

void movePlayer(GameState *game, int newX, int newY) {
    if (isValidMove(game, newX, newY)) {
        game->playerPos.x = newX;
        game->playerPos.y = newY;
        game->turns++;
        game->scores += (rand() % 5); // Add random score
    } else {
        printf("Move blocked! Invalid direction.\n");
    }
}

void playGame() {
    GameState game;
    initializeMaze(&game);
    char command[10];

    printf("Welcome to the Maze Game! Navigate through the maze to score points.\n");
    printf("You have %d turns to find your way.\n", MAX_TURNS);

    while (game.turns < MAX_TURNS) {
        displayMaze(&game);
        printf("Enter your move (up, down, left, right): ");
        scanf("%s", command);

        if (strcmp(command, "up") == 0) {
            movePlayer(&game, game.playerPos.x - 1, game.playerPos.y);
        } else if (strcmp(command, "down") == 0) {
            movePlayer(&game, game.playerPos.x + 1, game.playerPos.y);
        } else if (strcmp(command, "left") == 0) {
            movePlayer(&game, game.playerPos.x, game.playerPos.y - 1);
        } else if (strcmp(command, "right") == 0) {
            movePlayer(&game, game.playerPos.x, game.playerPos.y + 1);
        } else {
            printf("Invalid command. Try again.\n");
        }
    }

    printf("Game Over! You scored a total of %d points!\n", game.scores);
}

int main() {
    srand(time(NULL)); // Seed for randomness
    playGame();
    return 0;
}