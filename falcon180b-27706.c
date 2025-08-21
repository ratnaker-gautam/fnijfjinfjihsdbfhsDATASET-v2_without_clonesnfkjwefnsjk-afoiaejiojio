//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_WIDTH 20
#define MAX_HEIGHT 10
#define MAX_ITEMS 10

typedef struct {
    int x, y;
    char symbol;
} Room;

typedef struct {
    char name[10];
    char description[50];
} Item;

void generate_dungeon(Room rooms[MAX_ROOMS], int num_rooms) {
    int i, j, x, y;
    for (i = 0; i < num_rooms; i++) {
        rooms[i].x = rand() % MAX_WIDTH;
        rooms[i].y = rand() % MAX_HEIGHT;
        rooms[i].symbol = rand() % 10 + '0';
    }
    for (i = 0; i < num_rooms; i++) {
        for (j = 0; j < 4; j++) {
            x = rooms[i].x - 1 + rand() % 3;
            y = rooms[i].y - 1 + rand() % 3;
            if (x >= 0 && x < MAX_WIDTH && y >= 0 && y < MAX_HEIGHT &&
                rooms[i].symbol!= '0' && rooms[x + y * MAX_WIDTH].symbol == '0') {
                rooms[x + y * MAX_WIDTH].symbol = '1';
            }
        }
    }
}

void print_dungeon(Room rooms[MAX_ROOMS]) {
    int i, j;
    for (i = 0; i < MAX_HEIGHT; i++) {
        for (j = 0; j < MAX_WIDTH; j++) {
            if (rooms[i + j * MAX_HEIGHT].symbol == '0') {
                printf(" ");
            } else if (rooms[i + j * MAX_HEIGHT].symbol == '1') {
                printf("#");
            } else {
                printf("%c", rooms[i + j * MAX_HEIGHT].symbol);
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];
    generate_dungeon(rooms, rand() % 10 + 5);
    print_dungeon(rooms);
    return 0;
}