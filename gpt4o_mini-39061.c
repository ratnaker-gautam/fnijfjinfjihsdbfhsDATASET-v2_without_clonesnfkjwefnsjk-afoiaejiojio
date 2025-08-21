//GPT-4o-mini DATASET v1.0 Category: Procedurally Generated Maze ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define WALL '#'
#define PATH ' '

typedef struct {
    int x, y;
} Position;

char maze[HEIGHT][WIDTH];
Position start, end;

void initialize_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i % 2 == 0 || j % 2 == 0) {
                maze[i][j] = WALL; // Draw walls
            } else {
                maze[i][j] = PATH; // Create paths
            }
        }
    }

    // Define start and end positions
    start.x = 1; start.y = 1;
    end.x = WIDTH - 2; end.y = HEIGHT - 2;

    maze[start.y][start.x] = 'S'; // Start point
    maze[end.y][end.x] = 'E'; // End point
}

void carve_path(int x, int y) {
    int dx[] = {2, -2, 0, 0};
    int dy[] = {0, 0, 2, -2};
    int directions[4] = {0, 1, 2, 3};

    // Shuffle the directions
    for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }

    for (int i = 0; i < 4; i++) {
        int dir = directions[i];
        int nx = x + dx[dir];
        int ny = y + dy[dir];

        if (nx > 0 && ny > 0 && nx < WIDTH && ny < HEIGHT && maze[ny][nx] == PATH) {
            maze[y + dy[dir]/2][x + dx[dir]/2] = PATH; // Remove wall
            carve_path(nx, ny); // Recurse
        }
    }
}

void generate_maze() {
    srand(time(NULL)); // Seed for random number generation
    initialize_maze();
    carve_path(start.x, start.y);
}

void print_maze() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    generate_maze();
    print_maze();

    return 0;
}