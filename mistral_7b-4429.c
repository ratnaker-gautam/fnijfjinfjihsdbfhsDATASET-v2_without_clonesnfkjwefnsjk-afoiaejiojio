//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 10
#define MIN_TEMP -10
#define MAX_TEMP 50
#define RAIN_THRESHOLD 7

typedef struct {
    int temp;
    int precipitation;
} Weather;

Weather grid[WIDTH][HEIGHT];

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            grid[i][j].temp = MIN_TEMP + rand() % (MAX_TEMP - MIN_TEMP + 1);
            grid[i][j].precipitation = 0;
        }
    }
}

void print_grid() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            printf("%d ", grid[i][j].temp);
        }
        printf("\n");
    }
}

void update_weather(int i, int j) {
    int temp_sum = 0;
    int precipitation_sum = 0;
    int neighbors = 0;

    for (int x = i - 1; x <= i + 1; x++) {
        for (int y = j - 1; y <= j + 1; y++) {
            if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT && x != i || y != j) {
                temp_sum += grid[x][y].temp;
                precipitation_sum += grid[x][y].precipitation;
                neighbors++;
            }
        }
    }

    int avg_temp = temp_sum / neighbors;
    grid[i][j].temp = avg_temp;

    if (precipitation_sum > RAIN_THRESHOLD) {
        grid[i][j].precipitation += 1;
    } else {
        grid[i][j].precipitation = 0;
    }
}

int main() {
    init_grid();
    printf("Initial state:\n");
    print_grid();

    const int num_steps = 10;
    for (int step = 0; step < num_steps; step++) {
        for (int i = 0; i < WIDTH; i++) {
            for (int j = 0; j < HEIGHT; j++) {
                update_weather(i, j);
            }
        }
    }

    printf("\nFinal state:\n");
    print_grid();

    return 0;
}