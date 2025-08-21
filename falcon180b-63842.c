//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_ROOMS 50
#define MAX_MONSTERS 10
#define MAX_ITEMS 10

typedef struct {
    int x, y;
    char symbol;
} Room;

typedef struct {
    char name[20];
    int health;
    int attack;
} Monster;

typedef struct {
    char name[20];
    int value;
} Item;

void generate_dungeon(Room rooms[MAX_ROOMS], int num_rooms) {
    int i;
    for (i = 0; i < num_rooms; i++) {
        rooms[i].x = rand() % WIDTH;
        rooms[i].y = rand() % HEIGHT;
        rooms[i].symbol = rand() % 5 + 1; // 1: wall, 2: floor, 3: door, 4: treasure, 5: monster
    }
}

void print_dungeon(Room rooms[MAX_ROOMS], int num_rooms) {
    int i;
    for (i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");
    for (i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            if (rooms[i * WIDTH + j].symbol == 1) {
                printf("#");
            } else if (rooms[i * WIDTH + j].symbol == 2) {
                printf(" ");
            } else if (rooms[i * WIDTH + j].symbol == 3) {
                printf("+");
            } else if (rooms[i * WIDTH + j].symbol == 4) {
                printf("$");
            } else if (rooms[i * WIDTH + j].symbol == 5) {
                printf("M");
            }
        }
        printf("#\n");
    }
}

int main() {
    srand(time(0));
    Room rooms[MAX_ROOMS];
    int num_rooms = rand() % MAX_ROOMS + 1;
    generate_dungeon(rooms, num_rooms);
    print_dungeon(rooms, num_rooms);
    return 0;
}