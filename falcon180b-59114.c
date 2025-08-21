//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 20
#define POPULATION 100

typedef struct {
    int x;
    int y;
    int age;
    int alive;
} Cell;

void init(Cell *cells) {
    for (int i = 0; i < POPULATION; i++) {
        cells[i].x = rand() % WIDTH;
        cells[i].y = rand() % HEIGHT;
        cells[i].age = 0;
        cells[i].alive = rand() % 2;
    }
}

void print(Cell *cells) {
    for (int i = 0; i < POPULATION; i++) {
        if (cells[i].alive) {
            printf("#");
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

void nextGeneration(Cell *cells) {
    Cell newGeneration[POPULATION];
    int count = 0;

    for (int i = 0; i < POPULATION; i++) {
        int aliveNeighbours = 0;

        for (int j = -1; j <= 1; j++) {
            for (int k = -1; k <= 1; k++) {
                int index = (cells[i].x + j + WIDTH) % WIDTH * HEIGHT + (cells[i].y + k + HEIGHT) % HEIGHT;

                if (index >= 0 && index < POPULATION) {
                    aliveNeighbours += cells[index].alive;
                }
            }
        }

        if (cells[i].alive && (aliveNeighbours < 2 || aliveNeighbours > 3)) {
            newGeneration[count++] = cells[i];
        } else if (!cells[i].alive && aliveNeighbours == 3) {
            newGeneration[count++] = cells[i];
        }
    }

    for (int i = 0; i < POPULATION; i++) {
        cells[i] = newGeneration[i];
    }
}

int main() {
    srand(time(NULL));

    Cell cells[POPULATION];
    init(cells);

    while (1) {
        print(cells);
        nextGeneration(cells);
        usleep(100000);
    }

    return 0;
}