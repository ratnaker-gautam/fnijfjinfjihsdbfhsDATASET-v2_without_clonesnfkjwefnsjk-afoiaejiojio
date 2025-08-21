//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROOMS 5
#define ROOM_WIDTH 10
#define ROOM_HEIGHT 10

typedef struct {
    int x;
    int y;
} Coord;

Coord get_room_coord(int room_num) {
    Coord coord;
    coord.x = room_num % ROOM_WIDTH;
    coord.y = room_num / ROOM_WIDTH;
    return coord;
}

void print_maze(int maze[ROOM_WIDTH][ROOM_HEIGHT]) {
    for (int i = 0; i < ROOM_WIDTH; i++) {
        for (int j = 0; j < ROOM_HEIGHT; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

void print_room(int room_num) {
    Coord coord = get_room_coord(room_num);
    printf("Room %d:\n", room_num);
    printf("  X: %d, Y: %d\n", coord.x, coord.y);
}

void move_character(int room_num, int direction) {
    Coord coord = get_room_coord(room_num);
    switch (direction) {
        case 0:
            coord.x++;
            break;
        case 1:
            coord.x--;
            break;
        case 2:
            coord.y++;
            break;
        case 3:
            coord.y--;
            break;
    }
    room_num = coord.x + coord.y * ROOM_WIDTH;
    print_room(room_num);
}

void simulate_haunted_house(int rooms[ROOM_WIDTH][ROOM_HEIGHT]) {
    int room_num = 0;
    while (room_num < NUM_ROOMS) {
        int direction = rand() % 4;
        move_character(room_num, direction);
        room_num++;
    }
}

int main() {
    srand(time(NULL));
    int rooms[ROOM_WIDTH][ROOM_HEIGHT];
    simulate_haunted_house(rooms);
    return 0;
}