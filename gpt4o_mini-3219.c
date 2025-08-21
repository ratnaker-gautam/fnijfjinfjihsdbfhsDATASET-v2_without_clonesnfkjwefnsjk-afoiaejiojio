//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10

#define PATH ' '
#define WALL '#'

// Maze structure components
typedef struct {
    char maze[HEIGHT][WIDTH];
    int visited[HEIGHT][WIDTH];
} Maze;

void initializeMaze(Maze* m) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                m->maze[i][j] = WALL; // Create walls
            } else {
                m->maze[i][j] = PATH; // Create paths
            }
            m->visited[i][j] = 0; // Initialize visited array
        }
    }

    // Start carving paths
    srand(time(NULL));
    int start_x = 1;
    int start_y = 1;
    m->visited[start_y][start_x] = 1; // Mark start as visited
    carvePath(m, start_x, start_y);
}

void carvePath(Maze* m, int x, int y) {
    // Directions: up, down, left, right
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};

    // Randomly shuffle directions
    for (int i = 0; i < 4; i++) {
        int j = rand() % 4;
        int temp_x = dx[i];
        int temp_y = dy[i];
        dx[i] = dx[j];
        dy[i] = dy[j];
        dx[j] = temp_x;
        dy[j] = temp_y;
    }

    // Carve the maze
    for (int i = 0; i < 4; i++) {
        int new_x = x + 2 * dx[i];
        int new_y = y + 2 * dy[i];

        if (new_x > 0 && new_x < WIDTH && new_y > 0 && new_y < HEIGHT && !m->visited[new_y][new_x]) {
            m->maze[y + dy[i]][x + dx[i]] = PATH; // Remove wall between
            m->maze[new_y][new_x] = PATH; // Move to the new cell
            m->visited[new_y][new_x] = 1; // Mark new cell as visited

            // Recursively carve from new location
            carvePath(m, new_x, new_y);
        }
    }
}

void printMaze(Maze* m) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", m->maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Maze m;
    initializeMaze(&m);

    // Mark the starting point and the exit
    m.maze[1][1] = 'S'; // Start
    m.maze[HEIGHT-2][WIDTH-2] = 'E'; // End

    printf("Generated Maze:\n");
    printMaze(&m);

    return 0;
}