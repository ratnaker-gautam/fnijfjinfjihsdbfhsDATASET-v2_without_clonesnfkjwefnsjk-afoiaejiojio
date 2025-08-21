//Falcon-180B DATASET v1.0 Category: Procedurally Generated Maze ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 50
#define WALL '#'
#define PATH''

int maze[HEIGHT][WIDTH];
int start_x, start_y;
int end_x, end_y;

void generate_maze(int x, int y) {
    int dir = rand() % 4;
    int nx, ny;
    
    switch(dir) {
        case 0:
            ny = y - 1;
            break;
        case 1:
            nx = x + 1;
            ny = y;
            break;
        case 2:
            nx = x;
            ny = y + 1;
            break;
        case 3:
            nx = x - 1;
            ny = y;
            break;
    }
    
    if(nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT && maze[ny][nx] == WALL) {
        maze[y][x] |= (1 << dir);
        generate_maze(nx, ny);
    }
}

void print_maze() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
    
    generate_maze(0, rand() % HEIGHT);
    generate_maze(WIDTH - 1, rand() % HEIGHT);
    generate_maze(0, 0);
    generate_maze(WIDTH - 1, 0);
    generate_maze(0, HEIGHT - 1);
    generate_maze(WIDTH - 1, HEIGHT - 1);
    
    start_x = 0;
    start_y = 0;
    end_x = WIDTH - 1;
    end_y = HEIGHT - 1;
    
    while(start_x == end_x || start_y == end_y) {
        start_x = rand() % WIDTH;
        start_y = rand() % HEIGHT;
    }
    
    maze[start_y][start_x] &= ~(1 << (rand() % 4));
    maze[end_y][end_x] &= ~(1 << (rand() % 4));
    
    print_maze();
    
    return 0;
}