//MISTRAL-7B DATASET v1.0 Category: Maze Route Finder ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 21
#define HEIGHT 11
#define START_X 1
#define START_Y 1

// Define maze structure
typedef struct {
    bool visited;
    int x, y;
} cell;

// Define maze
cell maze[HEIGHT][WIDTH];

// Define functions
void print_maze();
bool is_valid_move(int x, int y);
void explore(int x, int y);

int main() {
    srand(time(NULL));

    // Initialize maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            maze[i][j].visited = false;
            maze[i][j].x = i;
            maze[i][j].y = j;
        }
    }

    // Generate random maze
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (!maze[i][j].visited) {
                explore(i, j);
            }
        }
    }

    // Print maze
    print_maze();

    // Find path from start to end
    int x = START_X, y = START_Y;
    int end_x = WIDTH - 2, end_y = HEIGHT - 2;

    while (x != end_x || y != end_y) {
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};

        int nx = x, ny = y;

        for (int i = 0; i < 4; i++) {
            int nx_new = nx + dx[i], ny_new = ny + dy[i];

            if (is_valid_move(nx_new, ny_new)) {
                x = nx_new;
                y = ny_new;
                break;
            }
        }
    }

    printf("Path found!\n");

    return 0;
}

// Print maze
void print_maze() {
    printf("~\\\\_/\\_\\~*\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (maze[i][j].visited)
                printf("#");
            else
                printf(".");
        }
        printf("\n");
    }
    printf("~\\\\_/\\_\\~*\n");
}

// Check if move is valid
bool is_valid_move(int x, int y) {
    if (x >= 0 && x < HEIGHT && y >= 0 && y < WIDTH && !maze[x][y].visited) {
        return true;
    }
    return false;
}

// Explore maze recursively
void explore(int x, int y) {
    maze[x][y].visited = true;

    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, 1, 0, -1};

    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];

        if (is_valid_move(nx, ny)) {
            maze[nx][ny].visited = true;
            explore(nx, ny);
        }
    }
}