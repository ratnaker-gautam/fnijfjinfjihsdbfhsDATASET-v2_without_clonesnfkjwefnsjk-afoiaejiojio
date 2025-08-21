//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 10

char grid[ROWS][COLS];

void init_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j] = 'S';
        }
    }
}

void print_grid() {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

void next_day(int row, int col) {
    int neighbors_sunny = 0;
    int neighbors_rainy = 0;
    int neighbors_cloudy = 0;

    for (int i = row - 1; i <= row + 1; i++) {
        for (int j = col - 1; j <= col + 1; j++) {
            if (i >= 0 && i < ROWS && j >= 0 && j < COLS) {
                if (grid[i][j] == 'S') {
                    neighbors_sunny++;
                } else if (grid[i][j] == 'R') {
                    neighbors_rainy++;
                } else {
                    neighbors_cloudy++;
                }
            }
        }
    }

    int sunny_prob = 33;
    int rainy_prob = 33;
    int cloudy_prob = 34;

    if (neighbors_sunny > 5) {
        sunny_prob += 10;
    } else if (neighbors_rainy > 5) {
        rainy_prob += 10;
    }

    int random_num = rand() % 100;

    if (random_num < sunny_prob) {
        grid[row][col] = 'S';
    } else if (random_num < sunny_prob + rainy_prob) {
        grid[row][col] = 'R';
    } else {
        grid[row][col] = 'C';
    }
}

void simulate_weather(int days) {
    srand(time(NULL));

    init_grid();

    for (int day = 1; day <= days; day++) {
        printf("\nDay %d:\n", day);
        print_grid();

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                next_day(i, j);
            }
        }
    }
}

int main() {
    simulate_weather(5);

    return 0;
}