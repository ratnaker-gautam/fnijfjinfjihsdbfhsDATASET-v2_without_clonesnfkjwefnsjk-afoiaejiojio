//Falcon2-11B DATASET v1.0 Category: Procedurally Generated Maze ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int maze[100][100];
int start[2];
int end[2];
int rows, cols;

void create_maze() {
    srand(time(NULL));
    int x, y;
    
    for (y = 0; y < rows; y++) {
        for (x = 0; x < cols; x++) {
            maze[y][x] = -1;
        }
    }
    
    start[0] = rand() % rows;
    start[1] = rand() % cols;
    end[0] = rand() % rows;
    end[1] = rand() % cols;
    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == -1) {
                maze[i][j] = 0;
                int dx = rand() % 2 - 1;
                int dy = rand() % 2 - 1;
                
                for (int k = 0; k < 2; k++) {
                    int nx = i + dx;
                    int ny = j + dy;
                    
                    if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && maze[nx][ny] == -1) {
                        maze[nx][ny] = 1;
                        maze[i][j] = 2;
                    }
                }
            }
        }
    }
}

void print_maze() {
    int x, y;
    for (y = 0; y < rows; y++) {
        for (x = 0; x < cols; x++) {
            if (maze[y][x] == 0) {
                printf(" ");
            } else if (maze[y][x] == 1) {
                printf("#");
            } else if (maze[y][x] == 2) {
                printf("S");
            } else if (maze[y][x] == 3) {
                printf("E");
            }
        }
        printf("\n");
    }
}

int main() {
    rows = 20;
    cols = 20;
    create_maze();
    print_maze();
    return 0;
}