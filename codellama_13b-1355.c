//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_SIZE 100
#define WALL_CHAR '#'
#define SPACE_CHAR ' '

// Function to generate a random integer between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random boolean value
int rand_bool() {
    return rand() % 2;
}

// Function to generate a random character
char rand_char() {
    return rand_bool() ? WALL_CHAR : SPACE_CHAR;
}

// Function to generate a random position on the map
int rand_pos(int size) {
    return rand_int(0, size - 1);
}

// Function to generate a random direction
int rand_dir() {
    return rand_int(0, 3);
}

// Function to generate a random step
int rand_step(int dir, int pos) {
    switch (dir) {
        case 0:
            return pos + 1;
        case 1:
            return pos - 1;
        case 2:
            return pos + MAP_SIZE;
        case 3:
            return pos - MAP_SIZE;
        default:
            return pos;
    }
}

// Function to generate a random maze
void generate_maze(char maze[MAP_SIZE][MAP_SIZE]) {
    int pos = rand_pos(MAP_SIZE);
    int dir = rand_dir();
    while (pos >= 0 && pos < MAP_SIZE) {
        maze[pos][pos] = rand_char();
        pos = rand_step(dir, pos);
        dir = rand_dir();
    }
}

// Function to print the maze
void print_maze(char maze[MAP_SIZE][MAP_SIZE]) {
    for (int i = 0; i < MAP_SIZE; i++) {
        for (int j = 0; j < MAP_SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[MAP_SIZE][MAP_SIZE];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}