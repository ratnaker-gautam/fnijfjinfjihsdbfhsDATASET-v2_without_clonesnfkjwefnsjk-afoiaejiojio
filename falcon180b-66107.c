//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 20
#define WALL_SYMBOL '#'
#define PATH_SYMBOL '.'
#define START_SYMBOL 'S'
#define END_SYMBOL 'E'

void generate_maze(char maze[SIZE][SIZE]) {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (i == 0 || j == 0 || i == SIZE - 1 || j == SIZE - 1) {
                maze[i][j] = WALL_SYMBOL;
            } else {
                maze[i][j] = rand() % 2 == 0? PATH_SYMBOL : WALL_SYMBOL;
            }
        }
    }
    maze[0][0] = START_SYMBOL;
    maze[SIZE - 1][SIZE - 1] = END_SYMBOL;
}

int get_neighbors(int x, int y, char maze[SIZE][SIZE]) {
    int count = 0;
    if (x > 0 && maze[x - 1][y] == PATH_SYMBOL) {
        count++;
    }
    if (y > 0 && maze[x][y - 1] == PATH_SYMBOL) {
        count++;
    }
    if (x < SIZE - 1 && maze[x + 1][y] == PATH_SYMBOL) {
        count++;
    }
    if (y < SIZE - 1 && maze[x][y + 1] == PATH_SYMBOL) {
        count++;
    }
    return count;
}

void print_maze(char maze[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char maze[SIZE][SIZE];
    generate_maze(maze);
    print_maze(maze);
    return 0;
}