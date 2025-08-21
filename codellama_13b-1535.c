//Code Llama-13B DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WALL '*'
#define SPACE ' '
#define START 'S'
#define END 'E'
#define PATH 'o'
#define VISITED 'v'
#define PATH_LENGTH 10

typedef struct {
    int x;
    int y;
} Position;

void print_maze(char maze[PATH_LENGTH][PATH_LENGTH]) {
    for (int i = 0; i < PATH_LENGTH; i++) {
        for (int j = 0; j < PATH_LENGTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int is_valid_position(char maze[PATH_LENGTH][PATH_LENGTH], int x, int y) {
    return x >= 0 && x < PATH_LENGTH && y >= 0 && y < PATH_LENGTH && maze[x][y] != WALL;
}

int is_start_position(char maze[PATH_LENGTH][PATH_LENGTH], int x, int y) {
    return maze[x][y] == START;
}

int is_end_position(char maze[PATH_LENGTH][PATH_LENGTH], int x, int y) {
    return maze[x][y] == END;
}

int is_visited(char maze[PATH_LENGTH][PATH_LENGTH], int x, int y) {
    return maze[x][y] == VISITED;
}

void mark_visited(char maze[PATH_LENGTH][PATH_LENGTH], int x, int y) {
    maze[x][y] = VISITED;
}

void move_position(Position *position, char direction) {
    switch (direction) {
        case 'U':
            position->y++;
            break;
        case 'D':
            position->y--;
            break;
        case 'L':
            position->x--;
            break;
        case 'R':
            position->x++;
            break;
    }
}

int find_path(char maze[PATH_LENGTH][PATH_LENGTH], Position start, Position end) {
    char path[PATH_LENGTH][PATH_LENGTH] = {0};
    Position current = start;
    path[current.x][current.y] = PATH;
    while (!is_end_position(maze, current.x, current.y)) {
        char directions[] = {'U', 'D', 'L', 'R'};
        for (int i = 0; i < 4; i++) {
            Position next = current;
            move_position(&next, directions[i]);
            if (is_valid_position(maze, next.x, next.y) && !is_visited(path, next.x, next.y)) {
                path[next.x][next.y] = PATH;
                current = next;
                break;
            }
        }
    }
    print_maze(path);
    return 0;
}

int main() {
    char maze[PATH_LENGTH][PATH_LENGTH] = {
        {WALL, WALL, WALL, WALL, WALL, WALL, WALL},
        {WALL, SPACE, SPACE, SPACE, SPACE, SPACE, WALL},
        {WALL, SPACE, SPACE, SPACE, SPACE, SPACE, WALL},
        {WALL, SPACE, SPACE, SPACE, SPACE, SPACE, WALL},
        {WALL, SPACE, SPACE, SPACE, SPACE, SPACE, WALL},
        {WALL, SPACE, SPACE, SPACE, SPACE, SPACE, WALL},
        {WALL, WALL, WALL, WALL, WALL, WALL, WALL}
    };
    Position start = {2, 1};
    Position end = {4, 5};
    find_path(maze, start, end);
    return 0;
}