//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

typedef struct {
    int x;
    int y;
} Point;

Point getRandomPoint() {
    Point point;
    point.x = rand() % WIDTH;
    point.y = rand() % HEIGHT;
    return point;
}

void generateMaze(char maze[HEIGHT][WIDTH]) {
    Point current;
    current = getRandomPoint();
    maze[current.y][current.x] = 'S';
    while (current.x != WIDTH - 1 || current.y != HEIGHT - 1) {
        Point next;
        next = getRandomPoint();
        if (next.x == current.x + 1 && next.y == current.y) {
            maze[current.y][current.x + 1] = 'E';
            maze[current.y][current.x] = ' ';
            current.x++;
        } else if (next.x == current.x - 1 && next.y == current.y) {
            maze[current.y][current.x - 1] = 'W';
            maze[current.y][current.x] = ' ';
            current.x--;
        } else if (next.x == current.x && next.y == current.y + 1) {
            maze[current.y + 1][current.x] = 'N';
            maze[current.y][current.x] = ' ';
            current.y++;
        } else if (next.x == current.x && next.y == current.y - 1) {
            maze[current.y - 1][current.x] = 'S';
            maze[current.y][current.x] = ' ';
            current.y--;
        }
    }
    maze[current.y][current.x] = 'E';
}

int main() {
    char maze[HEIGHT][WIDTH];
    srand(time(NULL));
    generateMaze(maze);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
    return 0;
}