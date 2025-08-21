//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define JULIET 'J'
#define ROMEO 'R'
#define WALL 'X'
#define PATH ' '

typedef struct {
    int x;
    int y;
} Point;

int main() {
    // Initialize the maze
    char maze[10][10] = {
        {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL},
        {WALL, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, WALL},
        {WALL, PATH, WALL, WALL, WALL, WALL, WALL, WALL, PATH, WALL},
        {WALL, PATH, PATH, PATH, JULIET, PATH, PATH, PATH, PATH, WALL},
        {WALL, PATH, WALL, WALL, WALL, WALL, WALL, WALL, PATH, WALL},
        {WALL, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, WALL},
        {WALL, PATH, WALL, WALL, WALL, WALL, WALL, WALL, PATH, WALL},
        {WALL, PATH, PATH, PATH, PATH, PATH, PATH, PATH, PATH, WALL},
        {WALL, PATH, WALL, WALL, WALL, WALL, WALL, WALL, PATH, WALL},
        {WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL, WALL}
    };

    // Find Romeo
    Point romeo;
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (maze[i][j] == ROMEO) {
                romeo.x = i;
                romeo.y = j;
                break;
            }
        }
    }

    // Find the path to Juliet
    Point path[100];
    int pathLength = 0;
    path[pathLength++] = romeo;

    while (maze[path[pathLength - 1].x][path[pathLength - 1].y] != JULIET) {
        // Check if we can move up
        if (path[pathLength - 1].x > 0 && maze[path[pathLength - 1].x - 1][path[pathLength - 1].y] != WALL) {
            path[pathLength++] = (Point) {path[pathLength - 1].x - 1, path[pathLength - 1].y};
        }
        // Check if we can move down
        else if (path[pathLength - 1].x < 9 && maze[path[pathLength - 1].x + 1][path[pathLength - 1].y] != WALL) {
            path[pathLength++] = (Point) {path[pathLength - 1].x + 1, path[pathLength - 1].y};
        }
        // Check if we can move left
        else if (path[pathLength - 1].y > 0 && maze[path[pathLength - 1].x][path[pathLength - 1].y - 1] != WALL) {
            path[pathLength++] = (Point) {path[pathLength - 1].x, path[pathLength - 1].y - 1};
        }
        // Check if we can move right
        else if (path[pathLength - 1].y < 9 && maze[path[pathLength - 1].x][path[pathLength - 1].y + 1] != WALL) {
            path[pathLength++] = (Point) {path[pathLength - 1].x, path[pathLength - 1].y + 1};
        }
    }

    // Print the path
    for (int i = 0; i < pathLength; i++) {
        maze[path[i].x][path[i].y] = PATH;
    }

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }

    return 0;
}