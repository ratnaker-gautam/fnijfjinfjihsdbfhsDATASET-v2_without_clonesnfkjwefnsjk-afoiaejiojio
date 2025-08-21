//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 50
#define MAX_ROOM_SIZE 10
#define NUM_ENEMIES 5
#define NUM_ITEMS 5

typedef struct {
    int x, y;
    int size;
} Room;

typedef struct {
    int x, y;
    char symbol;
} Entity;

Room rooms[MAX_ROOMS];
Entity player;
Entity enemies[NUM_ENEMIES];
Entity items[NUM_ITEMS];

void generate_map() {
    int i, j, k;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].x = rand() % MAX_ROOM_SIZE;
        rooms[i].y = rand() % MAX_ROOM_SIZE;
        rooms[i].size = rand() % (MAX_ROOM_SIZE - 2) + 1;
    }

    player.x = rand() % MAX_ROOM_SIZE;
    player.y = rand() % MAX_ROOM_SIZE;
    player.symbol = '@';

    for (i = 0; i < NUM_ENEMIES; i++) {
        do {
            enemies[i].x = rand() % MAX_ROOM_SIZE;
            enemies[i].y = rand() % MAX_ROOM_SIZE;
        } while (enemies[i].x == player.x && enemies[i].y == player.y);
        enemies[i].symbol = 'E';
    }

    for (i = 0; i < NUM_ITEMS; i++) {
        do {
            items[i].x = rand() % MAX_ROOM_SIZE;
            items[i].y = rand() % MAX_ROOM_SIZE;
        } while (items[i].x == player.x && items[i].y == player.y);
        items[i].symbol = 'I';
    }
}

void print_map() {
    int i, j;
    for (i = 0; i < MAX_ROOMS; i++) {
        for (j = 0; j < rooms[i].size; j++) {
            printf(" ");
        }
        printf("\n");
    }

    printf("%c", player.symbol);

    for (i = 0; i < NUM_ENEMIES; i++) {
        printf("%c", enemies[i].symbol);
    }

    for (i = 0; i < NUM_ITEMS; i++) {
        printf("%c", items[i].symbol);
    }
}

int main() {
    srand(time(0));
    generate_map();
    print_map();

    return 0;
}