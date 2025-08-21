//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Romeo and Juliet
/*
 * Rogue-like Game with Procedural Generation in a Romeo and Juliet style
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_ROOMS 10

typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

Room generate_room(int x, int y) {
    int width = rand() % 3 + 3;
    int height = rand() % 3 + 3;
    return (Room) { x, y, width, height };
}

void draw_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            printf("%c", '#');
        }
        printf("\n");
    }
}

void generate_maze(Room rooms[NUM_ROOMS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_ROOMS; i++) {
        rooms[i] = generate_room(rand() % WIDTH, rand() % HEIGHT);
    }
}

void draw_maze(Room rooms[NUM_ROOMS]) {
    for (int i = 0; i < NUM_ROOMS; i++) {
        draw_room(rooms[i]);
    }
}

int main() {
    Room rooms[NUM_ROOMS];
    generate_maze(rooms);
    draw_maze(rooms);
    return 0;
}