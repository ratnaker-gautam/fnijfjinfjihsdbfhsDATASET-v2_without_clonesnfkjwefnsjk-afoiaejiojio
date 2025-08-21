//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 30
#define NUM_CELLS (HEIGHT * WIDTH)

typedef struct {
    int temperature;
    int humidity;
} Cell;

void init_cells(Cell* cells) {
    for (int i = 0; i < NUM_CELLS; ++i) {
        cells[i].temperature = rand() % 101;
        cells[i].humidity = rand() % 101;
    }
}

void print_cells(Cell* cells) {
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            printf("%d ", cells[i * WIDTH + j].temperature);
        }
        printf("\n");
    }
}

void update_cell(Cell* cells, int index, int dt) {
    int i = index / WIDTH;
    int j = index % WIDTH;

    cells[index].temperature += dt;

    if (cells[index].temperature > 100) {
        cells[index].temperature = 100;
    }

    if (i > 0 && cells[index - WIDTH].temperature > cells[index].temperature) {
        cells[index].temperature = cells[index - WIDTH].temperature;
    }

    if (i < HEIGHT - 1 && cells[index + WIDTH].temperature > cells[index].temperature) {
        cells[index].temperature = cells[index + WIDTH].temperature;
    }

    if (j > 0 && cells[index - 1].temperature > cells[index].temperature) {
        cells[index].temperature = cells[index - 1].temperature;
    }

    if (j < WIDTH - 1 && cells[index + 1].temperature > cells[index].temperature) {
        cells[index].temperature = cells[index + 1].temperature;
    }
}

void simulate_weather(Cell* cells, int num_steps, int dt) {
    srand(time(NULL));
    init_cells(cells);

    for (int step = 0; step < num_steps; ++step) {
        for (int i = 0; i < NUM_CELLS; ++i) {
            update_cell(cells, i, dt);
        }
    }

    print_cells(cells);
}

int main() {
    Cell cells[NUM_CELLS];
    int num_steps = 100;
    int dt = 1;

    simulate_weather(cells, num_steps, dt);

    return 0;
}