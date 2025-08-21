//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_ROOMS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    int x1, y1, x2, y2;
} Room;

void generate_rooms(Room *rooms) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        int x1 = rand() % (WIDTH - 2) + 1;
        int y1 = rand() % (HEIGHT - 2) + 1;
        int x2 = rand() % (WIDTH - x1) + x1;
        int y2 = rand() % (HEIGHT - y1) + y1;
        rooms[i] = (Room){x1, y1, x2, y2};
    }
}

void print_rooms(Room *rooms) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = rooms[i].y1; j < rooms[i].y2; j++) {
            for (int k = rooms[i].x1; k < rooms[i].x2; k++) {
                printf(" ");
            }
            printf("\n");
        }
    }
}

void print_maze(Room *rooms) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        for (int j = rooms[i].y1; j < rooms[i].y2; j++) {
            for (int k = rooms[i].x1; k < rooms[i].x2; k++) {
                if (k == rooms[i].x1 || k == rooms[i].x2 - 1 || j == rooms[i].y1 || j == rooms[i].y2 - 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));
    Room rooms[NUM_ROOMS];
    generate_rooms(rooms);
    print_rooms(rooms);
    print_maze(rooms);
    return 0;
}