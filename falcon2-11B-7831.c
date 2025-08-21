//Falcon2-11B DATASET v1.0 Category: Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_ROWS 25
#define MAX_COLS 50

typedef struct {
    int x;
    int y;
} Coord;

int main() {
    srand(time(NULL));

    int rows = 0;
    int cols = 0;
    int grid[MAX_ROWS][MAX_COLS];
    int score = 0;

    while (rows < MAX_ROWS && cols < MAX_COLS) {
        grid[rows][cols] = rand() % 10;
        score += grid[rows][cols];

        if (grid[rows][cols] == 0) {
            printf("Blackout!\n");
            break;
        }

        if (grid[rows][cols] == 10) {
            printf("Critical hit!\n");
            score += 5;
        }

        rows++;
        cols++;
    }

    printf("Score: %d\n", score);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%3d ", grid[i][j]);
        }
        printf("\n");
    }

    return 0;
}