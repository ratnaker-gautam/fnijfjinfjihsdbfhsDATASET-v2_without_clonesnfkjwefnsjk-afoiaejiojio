//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_TREASURES 5
#define NUM_MONSTERS 3

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    char symbol;
    bool isAlive;
} Entity;

char dungeon[HEIGHT][WIDTH];
Entity player;
Entity treasures[NUM_TREASURES];
Entity monsters[NUM_MONSTERS];

void initializeDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '.';
        }
    }
}

void placeEntity(Entity *entity, char symbol) {
    do {
        entity->pos.x = rand() % WIDTH;
        entity->pos.y = rand() % HEIGHT;
    } while (dungeon[entity->pos.y][entity->pos.x] != '.');
    entity->symbol = symbol;
    entity->isAlive = true;
    dungeon[entity->pos.y][entity->pos.x] = symbol;
}

void printDungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void movePlayer(int dx, int dy) {
    int newX = player.pos.x + dx;
    int newY = player.pos.y + dy;
    
    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (dungeon[newY][newX] == '.') {
            dungeon[player.pos.y][player.pos.x] = '.';
            player.pos.x = newX;
            player.pos.y = newY;
            dungeon[player.pos.y][player.pos.x] = '@';
        } else if (dungeon[newY][newX] == 'T') {
            printf("You found a treasure!\n");
            dungeon[player.pos.y][player.pos.x] = '.';
            player.pos.x = newX;
            player.pos.y = newY;
            dungeon[player.pos.y][player.pos.x] = '@';
        } else if (dungeon[newY][newX] == 'M') {
            printf("You encountered a monster!\n");
            // Basic Monster encounter logic could be added here
        }
    }
}

int main() {
    srand(time(NULL));

    // Initialize the dungeon
    initializeDungeon();

    // Place player
    player.pos.x = 1;
    player.pos.y = 1;
    dungeon[player.pos.y][player.pos.x] = '@';

    // Place treasures
    for (int i = 0; i < NUM_TREASURES; i++) {
        placeEntity(&treasures[i], 'T');
    }

    // Place monsters
    for (int i = 0; i < NUM_MONSTERS; i++) {
        placeEntity(&monsters[i], 'M');
    }

    char command;
    while (true) {
        printDungeon();
        printf("Enter your move (w/a/s/d to move, q to quit): ");
        command = getchar();
        getchar(); // consume newline

        if (command == 'q') {
            break;
        } else if (command == 'w') {
            movePlayer(0, -1);
        } else if (command == 'a') {
            movePlayer(-1, 0);
        } else if (command == 's') {
            movePlayer(0, 1);
        } else if (command == 'd') {
            movePlayer(1, 0);
        }

        printf("\n");
    }

    return 0;
}