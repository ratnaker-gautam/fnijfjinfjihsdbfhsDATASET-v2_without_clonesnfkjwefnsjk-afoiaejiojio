//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_ROOMS 10
#define NUM_MONSTERS 5

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point location;
    bool is_alive;
} Monster;

typedef struct {
    Point location;
    int num_monsters;
    Monster monsters[NUM_MONSTERS];
} Room;

Room rooms[NUM_ROOMS];

void init_rooms() {
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i].location.x = rand() % 10;
        rooms[i].location.y = rand() % 10;
        rooms[i].num_monsters = rand() % NUM_MONSTERS;
        for (int j = 0; j < rooms[i].num_monsters; j++) {
            rooms[i].monsters[j].location.x = rand() % 10;
            rooms[i].monsters[j].location.y = rand() % 10;
            rooms[i].monsters[j].is_alive = true;
        }
    }
}

void print_room(Room room) {
    printf("Room location: (%d, %d)\n", room.location.x, room.location.y);
    printf("Number of monsters: %d\n", room.num_monsters);
    for (int i = 0; i < room.num_monsters; i++) {
        printf("Monster %d location: (%d, %d)\n", i, room.monsters[i].location.x, room.monsters[i].location.y);
        printf("Monster %d is alive: %s\n", i, room.monsters[i].is_alive ? "true" : "false");
    }
}

int main() {
    srand(time(NULL));

    init_rooms();

    for (int i = 0; i < NUM_ROOMS; i++) {
        print_room(rooms[i]);
    }

    return 0;
}