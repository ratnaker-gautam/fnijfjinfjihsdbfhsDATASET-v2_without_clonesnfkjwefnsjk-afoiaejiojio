//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 25
#define HEIGHT 25

// Function to print the maze
void print_maze(char maze[WIDTH][HEIGHT]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            if(maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }
}

// Function to generate a random maze using depth-first search algorithm
void generate_maze(char maze[WIDTH][HEIGHT]) {
    int x = 0, y = 0;
    maze[y][x] = 1;

    int directions[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int r = rand() % 4;
    int dx = directions[r][0];
    int dy = directions[r][1];

    while(1) {
        int nx = x + dx;
        int ny = y + dy;

        if(nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == 0) {
            maze[ny][nx] = 1;
            x = nx;
            y = ny;
        } else {
            int k;
            for(k = 0; k < 4; k++) {
                if(k!= r && (nx + directions[k][0] >= 0 && nx + directions[k][0] < WIDTH && ny + directions[k][1] >= 0 && ny + directions[k][1] < HEIGHT && maze[ny + directions[k][1]][nx + directions[k][0]] == 0)) {
                    break;
                }
            }

            if(k == 4) {
                break;
            }

            r = k;
            dx = directions[r][0];
            dy = directions[r][1];
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[WIDTH][HEIGHT];
    generate_maze(maze);

    print_maze(maze);

    return 0;
}