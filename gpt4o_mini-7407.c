//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PLAYER 'P'
#define WALL '#'
#define EMPTY ' '
#define ENEMY 'E'
#define TREASURE 'T'

typedef struct {
    int x, y;
} Position;

char dungeon[HEIGHT][WIDTH];
Position player, enemy;

void initializeDungeon() {
    // Fill dungeon with walls
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = WALL;
        }
    }

    // Create empty spaces
    for (int y = 1; y < HEIGHT - 1; y++) {
        for (int x = 1; x < WIDTH - 1; x++) {
            dungeon[y][x] = rand() % 3 == 0 ? WALL : EMPTY;
        }
    }

    // Place treasure
    int treasureX, treasureY;
    do {
        treasureX = rand() % (WIDTH - 2) + 1;
        treasureY = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[treasureY][treasureX] != EMPTY);
    dungeon[treasureY][treasureX] = TREASURE;

    // Place enemy
    do {
        enemy.x = rand() % (WIDTH - 2) + 1;
        enemy.y = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[enemy.y][enemy.x] != EMPTY);
    dungeon[enemy.y][enemy.x] = ENEMY;
}

void placePlayer() {
    do {
        player.x = rand() % (WIDTH - 2) + 1;
        player.y = rand() % (HEIGHT - 2) + 1;
    } while (dungeon[player.y][player.x] != EMPTY);
    dungeon[player.y][player.x] = PLAYER;
}

void printDungeon() {
    system("clear"); // clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.x + dx;
    int newY = player.y + dy;

    if (dungeon[newY][newX] == EMPTY || dungeon[newY][newX] == TREASURE) {
        dungeon[player.y][player.x] = EMPTY; // Empty the old position
        player.x = newX;
        player.y = newY;
        dungeon[player.y][player.x] = PLAYER; // Set the new position
    } else if (dungeon[newY][newX] == ENEMY) {
        printf("You've encountered an enemy! Game over!\n");
        exit(0);
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    placePlayer();

    char command;
    while (1) {
        printDungeon();
        printf("Use WASD to move (W=up, A=left, S=down, D=right): ");
        command = getchar();
        getchar(); // Consume newline character

        switch (command) {
            case 'w':
            case 'W':
                movePlayer(0, -1);
                break;
            case 'a':
            case 'A':
                movePlayer(-1, 0);
                break;
            case 's':
            case 'S':
                movePlayer(0, 1);
                break;
            case 'd':
            case 'D':
                movePlayer(1, 0);
                break;
            default:
                printf("Invalid command.\n");
        }

        if (dungeon[player.y][player.x] == TREASURE) {
            printf("Congratulations, you've found the treasure! You win!\n");
            break;
        }

        usleep(300000); // Slow down the loop to make it playable
    }
    
    return 0;
}