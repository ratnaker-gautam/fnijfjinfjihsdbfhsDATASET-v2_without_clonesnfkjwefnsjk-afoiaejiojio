//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 80
#define MAZE_HEIGHT 25
#define ROOM_WIDTH 5
#define ROOM_HEIGHT 3

typedef struct Room {
    int x;
    int y;
    int w;
    int h;
} Room;

Room generate_room(int x, int y) {
    Room room;
    room.x = x;
    room.y = y;
    room.w = ROOM_WIDTH;
    room.h = ROOM_HEIGHT;
    return room;
}

void print_room(Room room) {
    for (int i = room.y; i < room.y + room.h; i++) {
        for (int j = room.x; j < room.x + room.w; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Room rooms[100];
    int num_rooms = 0;

    for (int i = 0; i < 100; i++) {
        int x = rand() % MAZE_WIDTH;
        int y = rand() % MAZE_HEIGHT;
        Room room = generate_room(x, y);
        rooms[num_rooms] = room;
        num_rooms++;
    }

    for (int i = 0; i < num_rooms; i++) {
        print_room(rooms[i]);
    }

    return 0;
}