//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_ATTEMPTS 100

int maze[HEIGHT][WIDTH]; // The maze
int solution[HEIGHT][WIDTH]; // The solution
int attempts = 0; // Number of attempts to find solution

void generate_maze() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            maze[i][j] = rand() % 2; // 0 = wall, 1 = path
        }
    }

    // Set start and end points
    maze[0][0] = 1;
    maze[HEIGHT - 1][WIDTH - 1] = 1;
}

int find_solution() {
    int x = 0, y = 0;
    int dx = 0, dy = 1; // Move right and down

    while (x < HEIGHT && y < WIDTH) {
        if (maze[x][y] == 1) {
            solution[x][y] = 1;
            x++;
            y++;
        } else {
            if (dx == 0 && dy == 1) {
                dy = 0;
                dx = 1;
            } else if (dx == 0 && dy == 0) {
                dy = 1;
            } else if (dx == 1 && dy == 0) {
                dx = 0;
            } else {
                dx = 1;
                dy = 0;
            }
        }
    }

    return 1;
}

void print_maze(int show_solution) {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            if (maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("██");
            }
        }
        printf("\n");
    }

    if (show_solution) {
        for (i = 0; i < HEIGHT; i++) {
            for (j = 0; j < WIDTH; j++) {
                if (solution[i][j] == 1) {
                    printf("  ");
                } else {
                    printf("██");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    srand(time(NULL));
    generate_maze();

    int found_solution = 0;
    while (!found_solution && attempts < MAX_ATTEMPTS) {
        attempts++;
        found_solution = find_solution();
    }

    if (found_solution) {
        printf("Solution found in %d attempts:\n", attempts);
    } else {
        printf("No solution found after %d attempts.\n", attempts);
    }

    print_maze(1);

    return 0;
}