//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 50
#define MAX_ROOM_SIZE 10
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    int size;
} Room;

typedef struct {
    int x, y;
} Enemy;

Room rooms[MAX_ROOMS];
Enemy enemies[MAX_ENEMIES];

void generate_room(int index) {
    rooms[index].x = rand() % MAX_ROOM_SIZE;
    rooms[index].y = rand() % MAX_ROOM_SIZE;
    rooms[index].size = rand() % (MAX_ROOM_SIZE - 2) + 1;
}

void generate_rooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        generate_room(i);
    }
}

void generate_enemy(int index) {
    enemies[index].x = rand() % MAX_ROOM_SIZE;
    enemies[index].y = rand() % MAX_ROOM_SIZE;
}

void generate_enemies() {
    int i;
    for (i = 0; i < MAX_ENEMIES; i++) {
        generate_enemy(i);
    }
}

int main() {
    srand(time(NULL));

    generate_rooms();
    generate_enemies();

    return 0;
}