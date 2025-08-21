//Falcon-180B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 50
#define MAX_ROOM_SIZE 20

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point top_left;
    Point bottom_right;
} Room;

void generate_room(int room_index, Room *room) {
    int width = rand() % MAX_ROOM_SIZE + 1;
    int height = rand() % MAX_ROOM_SIZE + 1;
    int x = rand() % (MAX_ROOMS - width);
    int y = rand() % (MAX_ROOMS - height);

    room->top_left.x = x;
    room->top_left.y = y;
    room->bottom_right.x = x + width - 1;
    room->bottom_right.y = y + height - 1;
}

void generate_maze(Room *rooms, int num_rooms) {
    for (int i = 0; i < num_rooms; i++) {
        generate_room(i, &rooms[i]);
    }
}

int main() {
    srand(time(NULL));

    Room rooms[MAX_ROOMS];

    generate_maze(rooms, MAX_ROOMS);

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: ", i);
        for (int j = rooms[i].top_left.y; j <= rooms[i].bottom_right.y; j++) {
            for (int k = rooms[i].top_left.x; k <= rooms[i].bottom_right.x; k++) {
                if (k == rooms[i].top_left.x || k == rooms[i].bottom_right.x || j == rooms[i].top_left.y || j == rooms[i].bottom_right.y) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }

    return 0;
}