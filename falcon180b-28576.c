//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define START_X 0
#define START_Y 0
#define END_X 19
#define END_Y 9

char maze[HEIGHT][WIDTH];

void generate_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
    maze[0][0] = '.';
    maze[0][19] = '#';
    maze[HEIGHT - 1][19] = '#';
    maze[HEIGHT - 1][0] = '#';
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && maze[y][x] == '.') {
        return 1;
    }
    return 0;
}

int find_path(int x, int y) {
    if (x == END_X && y == END_Y) {
        return 1;
    }
    if (!is_valid_move(x, y)) {
        return 0;
    }
    maze[y][x] = '*';
    int result = 0;
    result |= find_path(x + 1, y);
    result |= find_path(x - 1, y);
    result |= find_path(x, y + 1);
    result |= find_path(x, y - 1);
    if (!result) {
        maze[y][x] = '.';
    }
    return result;
}

int main() {
    srand(time(NULL));
    generate_maze();
    print_maze();
    int result = find_path(START_X, START_Y);
    if (result) {
        printf("Found path!\n");
    } else {
        printf("No path found.\n");
    }
    return 0;
}