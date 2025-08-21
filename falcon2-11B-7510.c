//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100

int main() {
    char maze[MAX_LEN][MAX_LEN] = {0};
    char start[MAX_LEN] = {'A', 0};
    char end[MAX_LEN] = {'Z', 0};

    int x, y, dx, dy;
    int m, n;

    // Initialize maze
    for (m = 0; m < MAX_LEN; m++) {
        for (n = 0; n < MAX_LEN; n++) {
            maze[m][n] = '.';
        }
    }

    // Start position
    maze[start[0] - 'A'][start[1] - '0'] = '*';

    // End position
    maze[end[0] - 'A'][end[1] - '0'] = '*';

    // Print maze
    for (m = 0; m < MAX_LEN; m++) {
        for (n = 0; n < MAX_LEN; n++) {
            if (maze[m][n] == '*') {
                printf("*");
            } else {
                printf("%c", maze[m][n]);
            }
        }
        printf("\n");
    }

    // Initialize variables
    x = start[0] - 'A';
    y = start[1] - '0';
    dx = 0;
    dy = 1;

    printf("Maze Route Finder\n");
    printf("Start: %c%d\n", start[0], start[1]);
    printf("End:   %c%d\n", end[0], end[1]);
    printf("Direction: %d %d\n", dx, dy);

    // Find route
    while (maze[x][y]!= '*') {
        maze[x][y] = '.';

        if (maze[x + dx][y + dy] == '*') {
            dx = -dx;
            dy = -dy;
        }

        x += dx;
        y += dy;
    }

    maze[x][y] = '*';

    // Print route
    printf("Route:\n");
    for (m = 0; m < MAX_LEN; m++) {
        for (n = 0; n < MAX_LEN; n++) {
            if (maze[m][n] == '*') {
                printf("*");
            } else {
                printf("%c", maze[m][n]);
            }
        }
        printf("\n");
    }

    return 0;
}