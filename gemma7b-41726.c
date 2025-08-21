//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

int main() {

    char maze[MAX][MAX] = {{' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
                              {'S', ' ', 'E', ' ', ' ', ' ', ' ', ' ', ' ', ' '}};

    int x = 0, y = 0, d = 0;
    char direction = ' ';

    maze[x][y] = 'P';

    while (direction != 'E') {
        switch (direction) {
            case 'W':
                if (maze[x][y - 1] != '#') {
                    y--;
                } else {
                    direction = 'S';
                }
                break;
            case 'E':
                if (maze[x][y + 1] != '#') {
                    y++;
                } else {
                    direction = 'N';
                }
                break;
            case 'S':
                if (maze[x - 1][y] != '#') {
                    x--;
                } else {
                    direction = 'W';
                }
                break;
            case 'N':
                if (maze[x + 1][y] != '#') {
                    x++;
                } else {
                    direction = 'E';
                }
                break;
        }

        maze[x][y] = 'P';
    }

    return 0;
}