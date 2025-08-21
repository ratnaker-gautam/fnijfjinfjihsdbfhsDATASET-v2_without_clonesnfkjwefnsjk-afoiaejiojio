//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_ROWS 50
#define MAX_COLS 50

typedef struct {
    int row;
    int col;
} Cell;

Cell grid[MAX_ROWS][MAX_COLS];

void init_grid() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROWS; i++) {
        for (int j = 0; j < MAX_COLS; j++) {
            grid[i][j].row = i;
            grid[i][j].col = j;
        }
    }
}

int count_neighbors(Cell cell) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if ((i!= 0 || j!= 0) && grid[(cell.row + i) % MAX_ROWS][(cell.col + j) % MAX_COLS].row!= -1) {
                count++;
            }
        }
    }
    return count;
}

void *game_thread(void *arg) {
    Cell *cell_ptr = (Cell *) arg;
    while (1) {
        pthread_mutex_lock(&cell_ptr->row);
        int neighbors = count_neighbors(*cell_ptr);
        if (neighbors < 2 || neighbors > 3) {
            grid[cell_ptr->row][cell_ptr->col].row = -1;
        } else if (grid[cell_ptr->row][cell_ptr->col].row == 1 && neighbors == 2 || neighbors == 3) {
            grid[cell_ptr->row][cell_ptr->col].row = 1;
        } else if (grid[cell_ptr->row][cell_ptr->col].row == 0 && neighbors == 3) {
            grid[cell_ptr->row][cell_ptr->col].row = 1;
        }
        pthread_mutex_unlock(&cell_ptr->row);
        sleep(1);
    }
}

int main() {
    init_grid();
    pthread_t threads[MAX_ROWS * MAX_COLS];
    int row, col;
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            if (grid[row][col].row == 1) {
                pthread_create(&threads[row * MAX_COLS + col], NULL, game_thread, &grid[row][col]);
            }
        }
    }
    for (row = 0; row < MAX_ROWS; row++) {
        for (col = 0; col < MAX_COLS; col++) {
            if (grid[row][col].row == 1) {
                pthread_join(threads[row * MAX_COLS + col], NULL);
            }
        }
    }
    return 0;
}