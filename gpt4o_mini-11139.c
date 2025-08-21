//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY '.'
#define WALL '#'
#define PLAYER 'P'
#define TREASURE 'T'
#define MONSTER 'M'

typedef struct {
    int x, y;
} Position;

char dungeon[HEIGHT][WIDTH];
Position playerPos;

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 4 == 0) {
                dungeon[y][x] = WALL;
            } else {
                dungeon[y][x] = EMPTY;
            }
        }
    }
    dungeon[HEIGHT - 1][WIDTH - 1] = TREASURE; // Place treasure in the bottom-right corner
}

void placePlayer() {
    do {
        playerPos.x = rand() % WIDTH;
        playerPos.y = rand() % HEIGHT;
    } while (dungeon[playerPos.y][playerPos.x] != EMPTY);
    dungeon[playerPos.y][playerPos.x] = PLAYER;
}

void placeMonsters(int count) {
    for (int i = 0; i < count; i++) {
        int mx, my;
        do {
            mx = rand() % WIDTH;
            my = rand() % HEIGHT;
        } while (dungeon[my][mx] != EMPTY);
        dungeon[my][mx] = MONSTER;
    }
}

void displayDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = playerPos.x + dx;
    int newY = playerPos.y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (dungeon[newY][newX] == EMPTY || dungeon[newY][newX] == TREASURE) {
            dungeon[playerPos.y][playerPos.x] = EMPTY; // Clear old position
            playerPos.x = newX;
            playerPos.y = newY;
            dungeon[playerPos.y][playerPos.x] = PLAYER; // Set new position
            if (dungeon[newY][newX] == TREASURE) {
                printf("You found the treasure! You win!\n");
                exit(0);
            }
        } else if (dungeon[newY][newX] == MONSTER) {
            printf("A monster attacked you! Game Over!\n");
            exit(1);
        }
    }
}

int main() {
    srand(time(NULL));
    initializeDungeon();
    placePlayer();
    placeMonsters(5); // Place a few monsters

    char command;
    while (1) {
        system("clear"); // Clear the screen
        displayDungeon();
        printf("Move with WASD (W=up, A=left, S=down, D=right): ");
        scanf(" %c", &command);

        switch (command) {
            case 'w': movePlayer(0, -1); break;
            case 's': movePlayer(0, 1); break;
            case 'a': movePlayer(-1, 0); break;
            case 'd': movePlayer(1, 0); break;
            default: printf("Invalid command! Use W, A, S, D.\n");
        }
    }
    return 0;
}