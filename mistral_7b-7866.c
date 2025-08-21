//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define NUM_PAIRS 10

typedef struct {
    int value;
    int revealed;
} Cell;

Cell grid[WIDTH][HEIGHT];

void initialize() {
    int i, j, pair_index;

    srand(time(NULL));

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            grid[i][j].value = rand() % 25 + 1;
            grid[i][j].revealed = 0;
        }
    }

    for (pair_index = 0; pair_index < NUM_PAIRS; pair_index++) {
        int i, j;

        do {
            i = rand() % WIDTH;
            j = rand() % HEIGHT;
        } while (grid[i][j].revealed || grid[i][j].value == grid[i + 1][j].value || grid[i][j].value == grid[i][j + 1].value);

        grid[i][j].revealed = 1;
        grid[i + 1][j].revealed = 1;
    }
}

void print_grid() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            if (grid[i][j].revealed)
                printf("%2d ", grid[i][j].value);
            else
                printf("__ ");
        }
        printf("\n");
    }
}

int check_win() {
    int revealed_cells = 0;

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (grid[i][j].revealed)
                revealed_cells++;
        }
    }

    if (revealed_cells == NUM_PAIRS * 2)
        return 1;

    return 0;
}

int main() {
    int x, y;
    int revealed_cells = 0;
    int game_over = 0;

    initialize();

    while (!game_over) {
        print_grid();

        scanf("%d %d", &x, &y);

        if (x < 0 || x > WIDTH || y < 0 || y > HEIGHT) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        if (!grid[x][y].revealed) {
            grid[x][y].revealed = 1;
            revealed_cells++;
        }

        if (check_win()) {
            game_over = 1;
            printf("Congratulations! You've won!\n");
        }
    }

    return 0;
}