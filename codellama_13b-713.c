//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: authentic
// Generate a unique maze using a randomized algorithm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define TOTAL_ROOMS 5
#define MIN_ROOM_SIZE 3
#define MAX_ROOM_SIZE 10

// Struct to represent a room in the maze
typedef struct {
    int x;
    int y;
    int width;
    int height;
} Room;

// Struct to represent the maze
typedef struct {
    Room rooms[TOTAL_ROOMS];
    int width;
    int height;
} Maze;

// Function to generate a random integer between min and max
int randint(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random position for a room
int randpos(int width, int height) {
    return randint(0, width - 1) * randint(0, height - 1);
}

// Function to generate a random size for a room
int randsize(int min, int max) {
    return randint(min, max);
}

// Function to create a new room in the maze
Room create_room(int x, int y, int width, int height) {
    Room room;
    room.x = x;
    room.y = y;
    room.width = width;
    room.height = height;
    return room;
}

// Function to create a new maze
Maze create_maze(int width, int height, int total_rooms, int min_room_size, int max_room_size) {
    Maze maze;
    maze.width = width;
    maze.height = height;
    int i;
    for (i = 0; i < total_rooms; i++) {
        int x = randpos(width, height);
        int y = randpos(width, height);
        int size = randsize(min_room_size, max_room_size);
        maze.rooms[i] = create_room(x, y, size, size);
    }
    return maze;
}

// Function to print the maze
void print_maze(Maze maze) {
    int i;
    for (i = 0; i < TOTAL_ROOMS; i++) {
        int x = maze.rooms[i].x;
        int y = maze.rooms[i].y;
        int width = maze.rooms[i].width;
        int height = maze.rooms[i].height;
        int j;
        for (j = 0; j < height; j++) {
            int k;
            for (k = 0; k < width; k++) {
                if (x + k < maze.width && y + j < maze.height) {
                    printf("%c", '#');
                } else {
                    printf("%c", ' ');
                }
            }
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));
    Maze maze = create_maze(WIDTH, HEIGHT, TOTAL_ROOMS, MIN_ROOM_SIZE, MAX_ROOM_SIZE);
    print_maze(maze);
    return 0;
}