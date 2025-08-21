//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define W 25
#define H 25
#define X (rand() % W * 10)
#define Y (rand() % H * 10)

void drawMaze(char maze[H][W]) {
    int i, j;
    for(i = 0; i < H; i++) {
        for(j = 0; j < W; j++) {
            if(maze[i][j] == 1) {
                printf("  ");
            }
            else {
                printf("██");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    char maze[H][W];
    for(int i = 0; i < H; i++) {
        for(int j = 0; j < W; j++) {
            maze[i][j] = 0;
        }
    }
    maze[0][0] = 1;
    int x = 0, y = 0;
    while(1) {
        drawMaze(maze);
        if(x > 0 && maze[x - 1][y] == 0 && rand() % 2 == 0) {
            maze[x][y] = 1;
            maze[x - 1][y] = 1;
            x--;
        }
        else if(y > 0 && maze[x][y - 1] == 0 && rand() % 2 == 0) {
            maze[x][y] = 1;
            maze[x][y - 1] = 1;
            y--;
        }
        else if(x < H - 1 && maze[x + 1][y] == 0 && rand() % 2 == 0) {
            maze[x][y] = 1;
            maze[x + 1][y] = 1;
            x++;
        }
        else if(y < W - 1 && maze[x][y + 1] == 0 && rand() % 2 == 0) {
            maze[x][y] = 1;
            maze[x][y + 1] = 1;
            y++;
        }
        else {
            break;
        }
    }
    return 0;
}