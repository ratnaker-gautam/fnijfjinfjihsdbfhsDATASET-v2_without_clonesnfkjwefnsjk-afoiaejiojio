//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define HEIGHT 20
#define WIDTH 20
#define WALL '#'
#define PATH '.'
#define START 'S'
#define END 'E'

char maze[HEIGHT][WIDTH];

void generate_maze(int x, int y) {
    int dir = rand() % 4;
    switch(dir) {
        case 0:
            if(y > 0 && maze[x][y-1] == WALL) {
                maze[x][y-1] = PATH;
                generate_maze(x, y-1);
            }
            break;
        case 1:
            if(y < WIDTH-1 && maze[x][y+1] == WALL) {
                maze[x][y+1] = PATH;
                generate_maze(x, y+1);
            }
            break;
        case 2:
            if(x > 0 && maze[x-1][y] == WALL) {
                maze[x-1][y] = PATH;
                generate_maze(x-1, y);
            }
            break;
        case 3:
            if(x < HEIGHT-1 && maze[x+1][y] == WALL) {
                maze[x+1][y] = PATH;
                generate_maze(x+1, y);
            }
            break;
    }
}

void print_maze() {
    for(int i=0; i<HEIGHT; i++) {
        for(int j=0; j<WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_maze(0, 0);
    maze[0][0] = START;
    maze[HEIGHT-1][WIDTH-1] = END;
    print_maze();
    return 0;
}