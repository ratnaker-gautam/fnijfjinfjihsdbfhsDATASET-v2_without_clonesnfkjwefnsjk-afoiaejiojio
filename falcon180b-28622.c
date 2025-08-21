//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define START_X 0
#define START_Y 0
#define END_X 19
#define END_Y 9
#define WALL_CHAR '#'
#define PATH_CHAR '.'
#define EMPTY_CHAR''

void generate_maze(char maze[HEIGHT][WIDTH]);
void print_maze(const char maze[HEIGHT][WIDTH]);
int solve_maze(char maze[HEIGHT][WIDTH]);

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    print_maze(maze);
    int solution = solve_maze(maze);
    if (solution == 1) {
        printf("Solution found!\n");
    } else {
        printf("No solution found.\n");
    }
    return 0;
}

void generate_maze(char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            maze[i][j] = WALL_CHAR;
        }
    }
    maze[START_Y][START_X] = PATH_CHAR;
    maze[END_Y][END_X] = PATH_CHAR;
}

void print_maze(const char maze[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int solve_maze(char maze[HEIGHT][WIDTH]) {
    int x = START_X;
    int y = START_Y;
    while (y < END_Y || x < END_X) {
        if (maze[y][x] == PATH_CHAR) {
            if (y < END_Y && maze[y + 1][x] == PATH_CHAR) {
                y++;
            } else if (x < END_X && maze[y][x + 1] == PATH_CHAR) {
                x++;
            } else {
                return 0;
            }
        } else {
            int count = 0;
            if (y > START_Y && maze[y - 1][x] == PATH_CHAR) {
                count++;
            }
            if (x > START_X && maze[y][x - 1] == PATH_CHAR) {
                count++;
            }
            if (count == 1) {
                maze[y][x] = PATH_CHAR;
                if (y < END_Y && maze[y + 1][x] == WALL_CHAR) {
                    maze[y + 1][x] = PATH_CHAR;
                    y++;
                } else if (x < END_X && maze[y][x + 1] == WALL_CHAR) {
                    maze[y][x + 1] = PATH_CHAR;
                    x++;
                }
            }
        }
    }
    return 1;
}