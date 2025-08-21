//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25
#define MAX_ATTEMPTS 10000

typedef struct {
    int x;
    int y;
} Point;

void generate_maze(char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2? '.' : '#';
        }
    }
}

void print_maze(const char maze[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int is_valid_move(const char maze[HEIGHT][WIDTH], int x, int y, int dx, int dy) {
    if (x + dx < 0 || x + dx >= WIDTH || y + dy < 0 || y + dy >= HEIGHT) {
        return 0;
    }
    if (maze[y + dy][x + dx] == '#') {
        return 0;
    }
    return 1;
}

void find_route(char maze[HEIGHT][WIDTH], Point start, Point end) {
    int attempts = 0;
    while (attempts < MAX_ATTEMPTS) {
        if (start.x == end.x && start.y == end.y) {
            printf("Route found!\n");
            print_maze(maze);
            return;
        }
        attempts++;
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        if (is_valid_move(maze, start.x, start.y, dx, dy)) {
            maze[start.y + dy][start.x + dx] = '*';
            start.x += dx;
            start.y += dy;
        }
    }
    printf("No route found.\n");
    print_maze(maze);
}

int main() {
    srand(time(NULL));
    char maze[HEIGHT][WIDTH];
    generate_maze(maze);
    Point start = {0, 0};
    Point end = {WIDTH - 1, HEIGHT - 1};
    find_route(maze, start, end);
    return 0;
}