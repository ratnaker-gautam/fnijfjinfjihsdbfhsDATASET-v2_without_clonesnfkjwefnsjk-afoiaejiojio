//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_ROOMS 100
#define MAX_ROWS 20
#define MAX_COLS 50
#define MAX_ITEMS 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    char name[20];
    int x, y;
} Room;

typedef struct {
    char name[20];
    int x, y, count;
} Item;

Room rooms[MAX_ROOMS];
Item items[MAX_ITEMS];

int num_rooms = 0;
int num_items = 0;
int player_x = 0, player_y = 0;
int player_health = 100;

void generate_room(int x, int y) {
    Room room = {
       .name = "Room",
       .x = x,
       .y = y
    };
    rooms[num_rooms++] = room;
}

void generate_item(int x, int y) {
    Item item = {
       .name = "Item",
       .x = x,
       .y = y,
       .count = 1
    };
    items[num_items++] = item;
}

void generate_level(int level) {
    srand(time(NULL));
    num_rooms = 0;
    num_items = 0;
    for (int i = 0; i < level; i++) {
        int x = rand() % MAX_ROWS;
        int y = rand() % MAX_COLS;
        generate_room(x, y);
    }
    for (int i = 0; i < level * 2; i++) {
        int x = rand() % MAX_ROWS;
        int y = rand() % MAX_COLS;
        generate_item(x, y);
    }
}

int main() {
    int level = 1;
    srand(time(NULL));
    generate_level(level);
    printf("Level %d\n", level);
    return 0;
}