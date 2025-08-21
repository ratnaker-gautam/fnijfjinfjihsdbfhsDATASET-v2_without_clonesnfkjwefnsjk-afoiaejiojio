//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10
#define MAX_STEPS 100

typedef struct {
    int x;
    int y;
} Coord;

typedef struct {
    Coord start;
    Coord goal;
    Coord current;
    int steps;
} Maze;

void initialize_maze(Maze *maze) {
    maze->start.x = rand() % MAZE_WIDTH;
    maze->start.y = rand() % MAZE_HEIGHT;
    maze->goal.x = rand() % MAZE_WIDTH;
    maze->goal.y = rand() % MAZE_HEIGHT;
    maze->current.x = maze->start.x;
    maze->current.y = maze->start.y;
    maze->steps = 0;
}

void print_maze(Maze *maze) {
    for (int i = 0; i < MAZE_HEIGHT; i++) {
        for (int j = 0; j < MAZE_WIDTH; j++) {
            if (j == maze->current.x && i == maze->current.y) {
                printf("X");
            } else if (j == maze->goal.x && i == maze->goal.y) {
                printf("G");
            } else if (j == maze->start.x && i == maze->start.y) {
                printf("S");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int is_valid_move(Maze *maze, int x, int y) {
    return x >= 0 && x < MAZE_WIDTH && y >= 0 && y < MAZE_HEIGHT;
}

void move_to(Maze *maze, int x, int y) {
    maze->current.x = x;
    maze->current.y = y;
    maze->steps++;
}

void find_path(Maze *maze) {
    while (maze->current.x != maze->goal.x || maze->current.y != maze->goal.y) {
        int x = maze->current.x;
        int y = maze->current.y;
        if (is_valid_move(maze, x, y + 1)) {
            move_to(maze, x, y + 1);
        } else if (is_valid_move(maze, x + 1, y)) {
            move_to(maze, x + 1, y);
        } else if (is_valid_move(maze, x, y - 1)) {
            move_to(maze, x, y - 1);
        } else if (is_valid_move(maze, x - 1, y)) {
            move_to(maze, x - 1, y);
        }
    }
}

int main() {
    srand(time(NULL));
    Maze maze;
    initialize_maze(&maze);
    find_path(&maze);
    printf("Steps taken: %d\n", maze.steps);
    print_maze(&maze);
    return 0;
}