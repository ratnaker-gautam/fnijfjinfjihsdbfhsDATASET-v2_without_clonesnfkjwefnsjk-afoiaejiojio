//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 20
#define HEIGHT 20
#define NUM_MONSTERS 5
#define NUM_ITEMS 3
#define EMPTY ' '
#define PLAYER '@'
#define MONSTER 'M'
#define ITEM '!'
#define WALL '#'

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Monster;

typedef struct {
    int x, y;
} Item;

char dungeon[HEIGHT][WIDTH];
Player player;
Monster monsters[NUM_MONSTERS];
Item items[NUM_ITEMS];

void initializeDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                dungeon[i][j] = WALL;
            } else {
                dungeon[i][j] = EMPTY;
            }
        }
    }
}

void placePlayer() {
    player.x = rand() % (WIDTH - 2) + 1;
    player.y = rand() % (HEIGHT - 2) + 1;
    dungeon[player.y][player.x] = PLAYER;
}

void placeMonsters() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        do {
            monsters[i].x = rand() % (WIDTH - 2) + 1;
            monsters[i].y = rand() % (HEIGHT - 2) + 1;
        } while (dungeon[monsters[i].y][monsters[i].x] != EMPTY);
        
        dungeon[monsters[i].y][monsters[i].x] = MONSTER;
    }
}

void placeItems() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        do {
            items[i].x = rand() % (WIDTH - 2) + 1;
            items[i].y = rand() % (HEIGHT - 2) + 1;
        } while (dungeon[items[i].y][items[i].x] != EMPTY);
        
        dungeon[items[i].y][items[i].x] = ITEM;
    }
}

void displayDungeon() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", dungeon[i][j]);
        }
        printf("\n");
    }
}

void cleanup() {
    for (int i = 0; i < NUM_MONSTERS; i++) {
        dungeon[monsters[i].y][monsters[i].x] = EMPTY;
    }
    for (int i = 0; i < NUM_ITEMS; i++) {
        dungeon[items[i].y][items[i].x] = EMPTY;
    }
}

void movePlayer(char direction) {
    int newX = player.x;
    int newY = player.y;

    switch (direction) {
        case 'w': newY--; break;
        case 's': newY++; break;
        case 'a': newX--; break;
        case 'd': newX++; break;
    }

    if (dungeon[newY][newX] != WALL) {
        dungeon[player.y][player.x] = EMPTY;
        player.x = newX;
        player.y = newY;
        dungeon[player.y][player.x] = PLAYER;
    }
}

int main() {
    srand(time(NULL));

    initializeDungeon();
    placePlayer();
    placeMonsters();
    placeItems();

    char command;
    while (1) {
        displayDungeon();
        printf("Move (w/a/s/d) or 'q' to quit: ");
        scanf(" %c", &command);

        if (command == 'q') {
            break;
        }

        movePlayer(command);
        cleanup(); // cleaning up monsters and items for next iteration
        placeMonsters();
        placeItems();
    }

    return 0;
}