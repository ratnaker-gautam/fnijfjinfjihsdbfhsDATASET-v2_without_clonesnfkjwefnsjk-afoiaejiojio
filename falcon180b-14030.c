//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_SIZE 10
#define MAX_ITEMS 50

// Structure for rooms
typedef struct {
    int x, y;
    int size;
    char *name;
} Room;

// Structure for items
typedef struct {
    char *name;
    int value;
} Item;

// Function prototypes
void generate_dungeon(Room rooms[MAX_ROOMS]);
void print_dungeon(Room rooms[MAX_ROOMS]);
int rand_range(int min, int max);

int main() {
    srand(time(NULL));

    // Initialize rooms
    Room rooms[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].x = 0;
        rooms[i].y = 0;
        rooms[i].size = 0;
        rooms[i].name = NULL;
    }

    // Generate dungeon
    generate_dungeon(rooms);

    // Print dungeon
    print_dungeon(rooms);

    return 0;
}

void generate_dungeon(Room rooms[MAX_ROOMS]) {
    int num_rooms = rand_range(1, MAX_ROOMS);
    for (int i = 0; i < num_rooms; i++) {
        int x = rand_range(0, MAX_ROOM_SIZE - 1);
        int y = rand_range(0, MAX_ROOM_SIZE - 1);
        int size = rand_range(1, MAX_ROOM_SIZE);
        char *name = malloc(sizeof(char) * (size + 1));
        for (int j = 0; j < size; j++) {
            name[j] = rand() % 26 + 'a';
        }
        name[size] = '\0';
        rooms[i].x = x;
        rooms[i].y = y;
        rooms[i].size = size;
        rooms[i].name = name;
    }
}

void print_dungeon(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].name!= NULL) {
            printf("Room %d: %s (%dx%d)\n", i+1, rooms[i].name, rooms[i].size, rooms[i].size);
        }
    }
}

int rand_range(int min, int max) {
    return rand() % (max - min + 1) + min;
}