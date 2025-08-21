//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 40

#define TYPE_FLOOR 0
#define TYPE_WALL 1
#define TYPE_UPSTAIRS 2
#define TYPE_DOWNSTAIRS 3
#define TYPE_PLAYER 4
#define TYPE_MONSTER 5

#define MAX_MONSTERS 10

typedef struct {
    int x, y;
    int type;
} Entity;

char dungeon[DUNGEON_WIDTH][DUNGEON_HEIGHT];
Entity entities[MAX_MONSTERS + 1];
int num_monsters;

void generate_dungeon() {
    for (int i = 0; i < DUNGEON_WIDTH; i++) {
        for (int j = 0; j < DUNGEON_HEIGHT; j++) {
            dungeon[i][j] = TYPE_WALL;
        }
    }

    // Generate a random starting position for the player
    entities[0].x = rand() % DUNGEON_WIDTH;
    entities[0].y = rand() % DUNGEON_HEIGHT;
    dungeon[entities[0].x][entities[0].y] = TYPE_FLOOR;

    // Generate a random number of monsters
    num_monsters = rand() % MAX_MONSTERS;

    // Generate random positions for the monsters
    for (int i = 1; i <= num_monsters; i++) {
        entities[i].x = rand() % DUNGEON_WIDTH;
        entities[i].y = rand() % DUNGEON_HEIGHT;
        while (dungeon[entities[i].x][entities[i].y] != TYPE_FLOOR) {
            entities[i].x = rand() % DUNGEON_WIDTH;
            entities[i].y = rand() % DUNGEON_HEIGHT;
        }
        dungeon[entities[i].x][entities[i].y] = TYPE_MONSTER;
    }

    // Generate the stairs
    int upstair_x, upstair_y, downstair_x, downstair_y;
    do {
        upstair_x = rand() % DUNGEON_WIDTH;
        upstair_y = rand() % DUNGEON_HEIGHT;
    } while (dungeon[upstair_x][upstair_y] != TYPE_FLOOR);
    dungeon[upstair_x][upstair_y] = TYPE_UPSTAIRS;

    do {
        downstair_x = rand() % DUNGEON_WIDTH;
        downstair_y = rand() % DUNGEON_HEIGHT;
    } while (dungeon[downstair_x][downstair_y] != TYPE_FLOOR);
    dungeon[downstair_x][downstair_y] = TYPE_DOWNSTAIRS;
}

void print_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            switch (dungeon[j][i]) {
                case TYPE_FLOOR:
                    printf(".");
                    break;
                case TYPE_WALL:
                    printf("#");
                    break;
                case TYPE_UPSTAIRS:
                    printf("Λ");
                    break;
                case TYPE_DOWNSTAIRS:
                    printf("Ψ");
                    break;
                case TYPE_PLAYER:
                    printf("@");
                    break;
                case TYPE_MONSTER:
                    printf("M");
                    break;
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_dungeon();
    print_dungeon();

    return 0;
}