//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WALL '#'
#define PATH '*'
#define END '+'
#define MAX_WIDTH 40
#define MAX_HEIGHT 40

void generate_maze(int height, int width);
void print_maze(int height, int width);
int get_random_direction();
void move_to_random_location(int height, int width, int start_x, int start_y);
void random_walk(int height, int width);

int main() {
    srand(time(NULL));
    int height = 20;
    int width = 20;
    generate_maze(height, width);
    print_maze(height, width);
    random_walk(height, width);
    return 0;
}

void generate_maze(int height, int width) {
    int x, y;
    char maze[height][width];
    memset(maze, WALL, sizeof(maze));

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            if (x == 0 || x == width - 1 || y == 0 || y == height - 1) {
                maze[y][x] = PATH;
            }
        }
    }

    for (x = 1; x < width - 1; x++) {
        for (y = 1; y < height - 1; y++) {
            int random_direction = get_random_direction();
            if (maze[y + random_direction][x] == WALL && maze[y][x + random_direction] == WALL && maze[y - random_direction][x] == WALL && maze[y][x - random_direction] == WALL) {
                maze[y][x] = PATH;
            }
        }
    }

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

void print_maze(int height, int width) {
    int x, y;
    char maze[height][width];
    memset(maze, WALL, sizeof(maze));

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            if (x == 0 || x == width - 1 || y == 0 || y == height - 1) {
                maze[y][x] = END;
            }
        }
    }

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

int get_random_direction() {
    int random_direction = rand() % 4;
    if (random_direction == 0) {
        return 0;
    } else if (random_direction == 1) {
        return 1;
    } else if (random_direction == 2) {
        return 2;
    } else {
        return 3;
    }
}

void move_to_random_location(int height, int width, int start_x, int start_y) {
    int x, y;
    char maze[height][width];
    memset(maze, WALL, sizeof(maze));

    maze[start_y][start_x] = PATH;

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            if (maze[y][x] == WALL) {
                maze[y][x] = END;
            }
        }
    }

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
}

void random_walk(int height, int width) {
    int x, y;
    char maze[height][width];
    memset(maze, WALL, sizeof(maze));

    maze[1][1] = PATH;
    maze[1][1] = END;

    for (x = 0; x < width; x++) {
        for (y = 0; y < height; y++) {
            if (maze[y][x] == END) {
                printf("X: %d, Y: %d\n", x, y);
            }
        }
    }
}