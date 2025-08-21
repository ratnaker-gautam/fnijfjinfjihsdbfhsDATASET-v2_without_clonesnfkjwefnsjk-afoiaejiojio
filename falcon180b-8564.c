//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 20
#define MAX_ITEMS 100
#define MAX_ENEMIES 100
#define MAX_PLAYERS 1

typedef struct {
    int x;
    int y;
    char symbol;
} Room;

typedef struct {
    int x;
    int y;
    char symbol;
    int health;
} Enemy;

typedef struct {
    int x;
    int y;
    char symbol;
    int health;
    int attack;
} Player;

typedef struct {
    int x;
    int y;
    char symbol;
    int value;
} Item;

void generate_dungeon(Room rooms[MAX_ROOMS], int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        rooms[i].x = rand() % 50;
        rooms[i].y = rand() % 30;
        rooms[i].symbol = rand() % 6 + 1; // 1 = wall, 2 = floor, 3 = door, 4 = enemy, 5 = player, 6 = item
    }
}

int main() {
    srand(time(NULL));
    Room rooms[MAX_ROOMS];
    int num_rooms = rand() % 50 + 10;
    generate_dungeon(rooms, num_rooms);

    for (int i = 0; i < num_rooms; i++) {
        for (int j = 0; j < MAX_ROOM_SIZE; j++) {
            for (int k = 0; k < MAX_ROOM_SIZE; k++) {
                if (i >= 0 && i < num_rooms && j >= 0 && j < MAX_ROOM_SIZE && k >= 0 && k < MAX_ROOM_SIZE) {
                    printf("%c", rooms[i].symbol);
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    return 0;
}