//GPT-4o-mini DATASET v1.0 Category: Maze Route Finder ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define N 5
#define M 5

int maze[N][M] = {
    {1, 0, 1, 0, 1},
    {1, 0, 1, 1, 1},
    {1, 1, 1, 0, 0},
    {0, 0, 1, 1, 1},
    {1, 1, 1, 0, 1}
};

int visited[N][M] = {0};  // To track visited cells
int destination_found = 0;

typedef struct {
    int x;
    int y;
} Position;

// Function to print the path
void print_path(Position path[], int step) {
    printf("Path to destination:\n");
    for (int i = 0; i <= step; i++) {
        printf("(%d, %d) ", path[i].x, path[i].y);
    }
    printf("\n");
}

// Function to check valid moves
int is_valid_move(int x, int y) {
    return (x >= 0 && x < N && y >= 0 && y < M && maze[x][y] == 1 && !visited[x][y]);
}

// Recursive function to find the path
void* find_path(void* arg) {
    Position* pos = (Position*)arg;

    int x = pos->x;
    int y = pos->y;

    if (x == N-1 && y == M-1) {
        destination_found = 1;
        return NULL;
    }

    visited[x][y] = 1; // Mark this cell as visited
    Position path[N * M]; // Store path here
    path[0] = (Position){x, y};
    int step = 0;

    // Move down
    if (is_valid_move(x + 1, y)) {
        path[++step] = (Position){x + 1, y};
        find_path(&(path[step]));
        if (destination_found) {
            print_path(path, step);
            visited[x][y] = 0; // Backtrack
            return NULL;
        }
    }

    // Move right
    if (is_valid_move(x, y + 1)) {
        path[++step] = (Position){x, y + 1};
        find_path(&(path[step]));
        if (destination_found) {
            print_path(path, step);
            visited[x][y] = 0; // Backtrack
            return NULL;
        }
    }

    // Move up
    if (is_valid_move(x - 1, y)) {
        path[++step] = (Position){x - 1, y};
        find_path(&(path[step]));
        if (destination_found) {
            print_path(path, step);
            visited[x][y] = 0; // Backtrack
            return NULL;
        }
    }

    // Move left
    if (is_valid_move(x, y - 1)) {
        path[++step] = (Position){x, y - 1};
        find_path(&(path[step]));
        if (destination_found) {
            print_path(path, step);
            visited[x][y] = 0; // Backtrack
            return NULL;
        }
    }

    visited[x][y] = 0; // Backtrack if no destination found
    return NULL;
}

int main() {
    pthread_t thread;
    Position start = {0, 0}; // Starting position
    
    // Initialize the visited matrix
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            visited[i][j] = 0;
        }
    }

    pthread_create(&thread, NULL, find_path, (void*)&start);
    pthread_join(thread, NULL);

    if (!destination_found) {
        printf("No path found to the destination.\n");
    }

    return 0;
}