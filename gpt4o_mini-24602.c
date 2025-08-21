//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define MAX_PLAYERS 4

typedef struct {
    int x;
    int y;
    int id;
} Player;

char maze[SIZE][SIZE];
Player players[MAX_PLAYERS];
int playerCount = 0;

void initializeMaze() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (rand() % 4 == 0) {
                maze[i][j] = '#'; // Wall
            } else {
                maze[i][j] = '.'; // Path
            }
        }
    }
    maze[0][0] = '.'; // Start point
    maze[SIZE - 1][SIZE - 1] = '.'; // Exit point
}

void printMaze() {
    system("clear"); // Clear the console output
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int isPlayer = 0;
            for (int k = 0; k < playerCount; k++) {
                if (players[k].x == i && players[k].y == j) {
                    printf("%d ", players[k].id);
                    isPlayer = 1;
                }
            }
            if (!isPlayer) {
                printf("%c ", maze[i][j]);
            }
        }
        printf("\n");
    }
}

int movePlayer(int playerId, int dx, int dy) {
    int newX = players[playerId].x + dx;
    int newY = players[playerId].y + dy;

    if (newX >= 0 && newX < SIZE && newY >= 0 && newY < SIZE && maze[newX][newY] != '#') {
        players[playerId].x = newX;
        players[playerId].y = newY;
        return 1; // Move successful
    }
    return 0; // Move failed
}

void addPlayer(int id) {
    players[playerCount].id = id;
    players[playerCount].x = 0; // Start position
    players[playerCount].y = 0; // Start position
    playerCount++;
}

int main() {
    srand(time(NULL));
    initializeMaze();

    printf("Welcome to the Multiplayer Maze!\n");
    printf("Enter number of players (1-%d): ", MAX_PLAYERS);
    scanf("%d", &playerCount);
    if (playerCount < 1 || playerCount > MAX_PLAYERS) {
        playerCount = 1; // Default to 1 player
    }

    for (int i = 0; i < playerCount; i++) {
        addPlayer(i + 1);
    }

    int exitFound = 0;
    while (!exitFound) {
        printMaze();
        for (int i = 0; i < playerCount; i++) {
            int move;
            printf("Player %d, enter your move (W=up, S=down, A=left, D=right): ", players[i].id);
            char direction = getchar();
            getchar(); // Consume trailing newline

            switch (direction) {
                case 'W':
                case 'w':
                    if (movePlayer(i, -1, 0) && players[i].x == SIZE - 1 && players[i].y == SIZE - 1) {
                        exitFound = 1;
                    }
                    break;
                case 'S':
                case 's':
                    if (movePlayer(i, 1, 0) && players[i].x == SIZE - 1 && players[i].y == SIZE - 1) {
                        exitFound = 1;
                    }
                    break;
                case 'A':
                case 'a':
                    if (movePlayer(i, 0, -1) && players[i].x == SIZE - 1 && players[i].y == SIZE - 1) {
                        exitFound = 1;
                    }
                    break;
                case 'D':
                case 'd':
                    if (movePlayer(i, 0, 1) && players[i].x == SIZE - 1 && players[i].y == SIZE - 1) {
                        exitFound = 1;
                    }
                    break;
                default:
                    printf("Invalid move! Please use W, A, S, or D.\n");
                    break;
            }

            if (exitFound) {
                printf("Player %d has found the exit!\n", players[i].id);
                break;
            }
        }
        printf("\n");
    }

    return 0;
}