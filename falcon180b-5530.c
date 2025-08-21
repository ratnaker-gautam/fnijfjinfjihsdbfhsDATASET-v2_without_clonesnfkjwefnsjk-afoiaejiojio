//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 50

typedef struct {
    int x, y;
} Point;

typedef struct {
    char symbol;
    int color;
} Cell;

typedef struct {
    Point position;
    Cell cells[HEIGHT][WIDTH];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int num_rooms;
} Dungeon;

void generate_dungeon(Dungeon *dungeon) {
    int i, j, k;
    Room *room;

    srand(time(NULL));

    for (i = 0; i < MAX_ROOMS; i++) {
        room = &dungeon->rooms[i];
        room->position.x = rand() % WIDTH;
        room->position.y = rand() % HEIGHT;

        for (j = 0; j < HEIGHT; j++) {
            for (k = 0; k < WIDTH; k++) {
                room->cells[j][k].symbol = rand() % 10 + '0';
                room->cells[j][k].color = rand() % 8;
            }
        }
    }

    dungeon->num_rooms = i;
}

void print_dungeon(const Dungeon *dungeon) {
    int i, j, k;
    Room *room;

    for (i = 0; i < dungeon->num_rooms; i++) {
        room = &dungeon->rooms[i];

        for (j = 0; j < HEIGHT; j++) {
            for (k = 0; k < WIDTH; k++) {
                printf("%c", room->cells[j][k].symbol);
            }
            printf("\n");
        }
    }
}

int main() {
    Dungeon dungeon;

    generate_dungeon(&dungeon);
    print_dungeon(&dungeon);

    return 0;
}