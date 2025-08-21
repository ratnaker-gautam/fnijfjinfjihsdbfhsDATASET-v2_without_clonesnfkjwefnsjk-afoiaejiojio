//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

#define MAZE_SIZE 5

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point start;
    Point end;
    char maze[MAZE_SIZE][MAZE_SIZE];
    bool visited[MAZE_SIZE][MAZE_SIZE];
} Maze;

bool is_valid_move(Maze* maze, Point* point) {
    return point->x >= 0 && point->x < MAZE_SIZE &&
           point->y >= 0 && point->y < MAZE_SIZE &&
           maze->maze[point->x][point->y] != '#' &&
           !maze->visited[point->x][point->y];
}

bool find_path(Maze* maze, Point* current, Point* goal) {
    if (current->x == goal->x && current->y == goal->y) {
        return true;
    }

    maze->visited[current->x][current->y] = true;

    Point neighbors[4] = {
        {current->x - 1, current->y},
        {current->x + 1, current->y},
        {current->x, current->y - 1},
        {current->x, current->y + 1}
    };

    for (int i = 0; i < 4; i++) {
        Point* neighbor = &neighbors[i];
        if (is_valid_move(maze, neighbor)) {
            if (find_path(maze, neighbor, goal)) {
                return true;
            }
        }
    }

    maze->visited[current->x][current->y] = false;

    return false;
}

void print_maze(Maze* maze) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze->maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Maze maze = {
        {0, 0}, {MAZE_SIZE - 1, MAZE_SIZE - 1},
        {
            {'#', '#', '#', '#', '#'},
            {'#', ' ', ' ', ' ', '#'},
            {'#', ' ', '#', ' ', '#'},
            {'#', ' ', ' ', ' ', '#'},
            {'#', '#', '#', '#', '#'}
        },
        {{false}}
    };

    if (find_path(&maze, &maze.start, &maze.end)) {
        printf("Found path:\n");
        print_maze(&maze);
    } else {
        printf("No path found.\n");
    }

    return 0;
}