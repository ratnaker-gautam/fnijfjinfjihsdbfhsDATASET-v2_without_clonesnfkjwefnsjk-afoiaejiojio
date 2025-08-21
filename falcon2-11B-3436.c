//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    int x;
    int y;
    int d;
} Node;

typedef struct {
    Node start;
    Node end;
    int size;
} Maze;

void print_maze(Maze* maze) {
    printf("Maze size: %d\n", maze->size);
    printf("Start: (%d, %d)\n", maze->start.x, maze->start.y);
    printf("End: (%d, %d)\n", maze->end.x, maze->end.y);
    printf("Node list: ");
    for (int i = 0; i < maze->size; i++) {
        printf("%d ", i);
    }
    printf("\n");
}

bool is_valid(Maze* maze, int x, int y) {
    if (x >= 0 && x < maze->size && y >= 0 && y < maze->size) {
        return true;
    }
    return false;
}

void print_path(Maze* maze, int* path, int size) {
    printf("Path: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

void print_maze_with_path(Maze* maze, int* path, int size) {
    printf("Maze with path: ");
    for (int i = 0; i < maze->size; i++) {
        for (int j = 0; j < maze->size; j++) {
            if (i == path[j]) {
                printf("* ");
            } else {
                printf("%d ", i);
            }
        }
        printf("\n");
    }
}

void print_maze_back(Maze* maze, int* path, int size) {
    printf("Maze back: ");
    for (int i = size - 1; i >= 0; i--) {
        printf("%d ", path[i]);
    }
    printf("\n");
}

void solve_maze(Maze* maze) {
    int visited[maze->size][maze->size];
    memset(visited, 0, sizeof(visited));

    int path[maze->size];
    int path_size = 0;

    Node current = maze->start;
    path[path_size++] = current.x;
    path[path_size++] = current.y;

    while (current.x!= maze->end.x || current.y!= maze->end.y) {
        visited[current.x][current.y] = 1;
        int neighbors[4] = {
            (current.x > 0? current.x - 1 : 0),
            (current.x < maze->size - 1? current.x + 1 : 0),
            (current.y > 0? current.y - 1 : 0),
            (current.y < maze->size - 1? current.y + 1 : 0)
        };
        for (int i = 0; i < 4; i++) {
            if (is_valid(maze, neighbors[i], neighbors[i])) {
                Node neighbor = { neighbors[i], current.y, current.d };
                if (visited[neighbor.x][neighbor.y] == 0) {
                    path_size++;
                    path[path_size - 1] = neighbor.x;
                    path[path_size - 1] = neighbor.y;
                    current = neighbor;
                }
            }
        }
    }
    path_size++;
    path[path_size - 1] = maze->end.x;
    path[path_size - 1] = maze->end.y;
}

int main() {
    int maze_size = 10;
    Maze maze = { { { 0, 0, 1 }, { 0, 0, 0 }, 0 }, { { 5, 5, 0 }, { 0, 0, 0 }, 0 }, 3 };

    print_maze(&maze);
    printf("\n");

    int* path = malloc(maze.size * sizeof(int));
    solve_maze(&maze);
    print_maze_with_path(&maze, path, maze.size);
    print_maze_back(&maze, path, maze.size);

    return 0;
}