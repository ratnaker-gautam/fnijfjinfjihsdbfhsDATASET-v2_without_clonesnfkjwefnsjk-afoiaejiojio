//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_WIDTH 20
#define MAZE_HEIGHT 10

int maze[MAZE_WIDTH][MAZE_HEIGHT];
int start_x, start_y, end_x, end_y;

void generate_maze() {
    srand(time(NULL));

    for (int x = 0; x < MAZE_WIDTH; x++) {
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            maze[x][y] = 0;
        }
    }

    start_x = rand() % MAZE_WIDTH;
    start_y = rand() % MAZE_HEIGHT;
    maze[start_x][start_y] = 1;

    end_x = rand() % MAZE_WIDTH;
    end_y = rand() % MAZE_HEIGHT;
    maze[end_x][end_y] = 2;

    int visited[MAZE_WIDTH][MAZE_HEIGHT];
    for (int x = 0; x < MAZE_WIDTH; x++) {
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            visited[x][y] = 0;
        }
    }

    int current_x = start_x;
    int current_y = start_y;
    visited[current_x][current_y] = 1;

    while (current_x != end_x || current_y != end_y) {
        int possible_moves[4];
        possible_moves[0] = current_x - 1;
        possible_moves[1] = current_x + 1;
        possible_moves[2] = current_y - 1;
        possible_moves[3] = current_y + 1;

        for (int i = 0; i < 4; i++) {
            if (possible_moves[i] >= 0 && possible_moves[i] < MAZE_WIDTH && maze[possible_moves[i]][current_y] == 0) {
                maze[possible_moves[i]][current_y] = 1;
                visited[possible_moves[i]][current_y] = 1;
                current_x = possible_moves[i];
                break;
            }
        }
    }
}

void print_maze() {
    for (int x = 0; x < MAZE_WIDTH; x++) {
        for (int y = 0; y < MAZE_HEIGHT; y++) {
            if (maze[x][y] == 0) {
                printf(" ");
            } else if (maze[x][y] == 1) {
                printf("#");
            } else if (maze[x][y] == 2) {
                printf("E");
            }
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();
    return 0;
}