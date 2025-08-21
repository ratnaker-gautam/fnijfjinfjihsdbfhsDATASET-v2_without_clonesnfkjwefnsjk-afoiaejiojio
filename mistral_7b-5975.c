//MISTRAL-7B DATASET v1.0 Category: Weather simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 31

typedef struct {
    int weather;
    int temperature;
} Cell;

void print_weather(int weather) {
    switch (weather) {
        case 0: printf("~"); break;
        case 1: printf("*"); break;
        case 2: printf("! ");
    }
}

void print_cell(Cell cell) {
    printf("%2d ", cell.temperature);
    print_weather(cell.weather);
}

void update_weather(Cell *cell) {
    int rand_num = rand() % 3;

    switch (rand_num) {
        case 0:
            cell->weather = 0;
            break;
        case 1:
            cell->weather = 1;
            break;
        case 2:
            cell->weather = 2;
            break;
    }
}

void print_grid(Cell grid[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", 176);
            print_cell(grid[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Cell grid[ROWS][COLS];

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            grid[i][j].weather = 2;
            grid[i][j].temperature = 20;
        }
    }

    int iteration = 0;

    while (iteration < 50) {
        system("clear");
        print_grid(grid);

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                update_weather(&grid[i][j]);
            }
        }

        iteration++;
        sleep(1);
    }

    return 0;
}