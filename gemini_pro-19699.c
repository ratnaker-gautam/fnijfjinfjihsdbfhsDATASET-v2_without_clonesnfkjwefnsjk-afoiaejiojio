//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAZE_SIZE 10

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    char **maze;
    point start;
    point end;
} maze_t;

void print_maze(maze_t *maze) {
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            printf("%c", maze->maze[i][j]);
        }
        printf("\n");
    }
}

int is_path_valid(maze_t *maze, point p) {
    if (p.x < 0 || p.x >= MAZE_SIZE || p.y < 0 || p.y >= MAZE_SIZE) {
        return 0;
    }
    if (maze->maze[p.x][p.y] == '#') {
        return 0;
    }
    return 1;
}

int find_path(maze_t *maze, point current, point end) {
    if (current.x == end.x && current.y == end.y) {
        return 1;
    }

    if (!is_path_valid(maze, current)) {
        return 0;
    }

    maze->maze[current.x][current.y] = '#';

    if (find_path(maze, (point){current.x + 1, current.y}, end)) {
        return 1;
    }
    if (find_path(maze, (point){current.x - 1, current.y}, end)) {
        return 1;
    }
    if (find_path(maze, (point){current.x, current.y + 1}, end)) {
        return 1;
    }
    if (find_path(maze, (point){current.x, current.y - 1}, end)) {
        return 1;
    }

    maze->maze[current.x][current.y] = ' ';

    return 0;
}

int main() {
    maze_t maze = {
        .maze = {
            "##########",
            "#        #",
            "# # # ## #",
            "# # #    #",
            "# ##  ## #",
            "# #  #  ##",
            "# # ##  ##",
            "# #  #   #",
            "# ## # ## #",
            "##########",
        },
        .start = {1, 1},
        .end = {8, 8},
    };

    print_maze(&maze);

    if (find_path(&maze, maze.start, maze.end)) {
        printf("Path found!\n");
        print_maze(&maze);
    } else {
        printf("No path found.\n");
    }

    return 0;
}