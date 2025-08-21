//MISTRAL-7B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 32
#define HEIGHT 20
#define DEPTH 10

typedef struct {
    int x, y;
} point;

typedef struct {
    char c;
    int value;
} cell;

cell dungeon[DEPTH][WIDTH][HEIGHT];
point player = {WIDTH / 2, HEIGHT - 1};
point treasure = {0};

void init() {
    srand(time(NULL));
    for (int z = 0; z < DEPTH; z++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                dungeon[z][x][y].c = ' ';
                dungeon[z][x][y].value = 0;
            }
        }
    }

    placeTreasure();
    generateFloor();
}

void placeTreasure() {
    do {
        treasure.x = rand() % WIDTH;
        treasure.y = rand() % HEIGHT;
    } while (dungeon[0][treasure.x][treasure.y].value != 0);

    dungeon[DEPTH - 1][treasure.x][treasure.y].value = 100;
    dungeon[DEPTH - 1][treasure.x][treasure.y].c = 'T';
}

void generateFloor() {
    int walls = rand() % (WIDTH * HEIGHT / 2) + 1;

    for (int z = 0; z < DEPTH - 1; z++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                if (rand() % 2 == 0) {
                    dungeon[z][x][y].value = 1;
                    dungeon[z][x][y].c = '#';
                } else {
                    if (--walls == 0) break;
                    dungeon[z][x][y].c = ' ';
                }
            }
        }
    }
}

void printDungeon() {
    for (int z = 0; z < DEPTH; z++) {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                printf("%c", dungeon[z][x][y].c);
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    init();
    printDungeon();

    while (1) {
        // Add player movement and other game mechanics here
    }

    return 0;
}