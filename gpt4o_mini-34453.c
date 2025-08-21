//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 21
#define MAZE_HEIGHT 21

#define WALL '#'
#define PATH ' '

char maze[MAZE_HEIGHT][MAZE_WIDTH];

// Directions: up, right, down, left
int dx[] = {-2, 0, 2, 0};
int dy[] = {0, 2, 0, -2};

void initialize_maze() {
    for(int i = 0; i < MAZE_HEIGHT; i++) {
        for(int j = 0; j < MAZE_WIDTH; j++) {
            maze[i][j] = WALL;
        }
    }
}

void print_maze() {
    for(int i = 0; i < MAZE_HEIGHT; i++) {
        for(int j = 0; j < MAZE_WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(int x, int y) {
    maze[y][x] = PATH;

    for(int i = 0; i < 4; i++) {
        // Randomize direction
        int direction = rand() % 4;

        int nx = x + dx[direction];
        int ny = y + dy[direction];

        // Check boundaries
        if(nx > 0 && nx < MAZE_WIDTH && ny > 0 && ny < MAZE_HEIGHT && maze[ny][nx] == WALL) {
            maze[y + dy[direction] / 2][x + dx[direction] / 2] = PATH; // Create a passage
            generate_maze(nx, ny);
        }

        // For random direction
        int temp_dx = dx[i];
        int temp_dy = dy[i];
        dx[i] = dx[direction];
        dy[i] = dy[direction];
        dx[direction] = temp_dx;
        dy[direction] = temp_dy;
    }
}

int main() {
    srand(time(NULL));
    initialize_maze();

    int start_x = 1;
    int start_y = 1;
    generate_maze(start_x, start_y);

    printf("====== Post-Apocalyptic Maze ======\n");
    print_maze();
    printf("===================================\n");

    return 0;
}