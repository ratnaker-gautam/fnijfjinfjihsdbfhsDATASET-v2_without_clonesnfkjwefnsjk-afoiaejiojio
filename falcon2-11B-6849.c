//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char name[50];
    int level;
    int hp;
    int attack;
    int defense;
} player;

typedef struct {
    char name[50];
    int level;
    int hp;
    int attack;
    int defense;
} enemy;

typedef struct {
    int x;
    int y;
    char name[50];
} room;

void generate_room(room* room, int width, int height) {
    // Generate a random room with walls and doors
    room->x = rand() % width;
    room->y = rand() % height;
    srand(time(NULL));
    int wall_chance = rand() % 10;
    int door_chance = rand() % 10;
    int door_open_chance = rand() % 100;

    if (wall_chance < 5) {
        room->name[0] = 'W';
        room->name[1] = '\0';
    } else {
        room->name[0] = '.';
        room->name[1] = '\0';
    }

    if (door_chance < 5) {
        room->name[0] = 'D';
        room->name[1] = '\0';
    } else {
        room->name[0] = '.';
        room->name[1] = '\0';
    }

    if (door_open_chance < 50) {
        room->name[0] = 'o';
        room->name[1] = '\0';
    } else {
        room->name[0] = '.';
        room->name[1] = '\0';
    }
}

void print_room(room room) {
    printf("Room: %c%c\n", room.name[0], room.name[1]);
}

int main() {
    srand(time(NULL));

    // Generate a world with 10 rooms
    int width = 20;
    int height = 10;
    room rooms[10];
    for (int i = 0; i < 10; i++) {
        generate_room(&rooms[i], width, height);
    }

    // Print the rooms
    printf("Rooms:\n");
    for (int i = 0; i < 10; i++) {
        print_room(rooms[i]);
    }

    return 0;
}