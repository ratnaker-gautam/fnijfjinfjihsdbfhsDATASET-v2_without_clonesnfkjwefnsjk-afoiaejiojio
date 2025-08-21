//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: future-proof
#include<stdio.h>
#include<stdlib.h>

#define ROWS 10
#define COLS 10
#define MAX_WAIT 100
#define MAX_SPEED 5

//struct for each cell in the grid
typedef struct {
    int x, y;
    int speed;
    int wait;
} Cell;

//function to initialize the grid
void initGrid(Cell grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            grid[i][j].x = i;
            grid[i][j].y = j;
            grid[i][j].speed = rand() % MAX_SPEED + 1;
            grid[i][j].wait = rand() % MAX_WAIT;
        }
    }
}

//function to print the grid
void printGrid(Cell grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%d ", grid[i][j].speed);
        }
        printf("\n");
    }
}

//function to move cars and update grid
void moveCars(Cell grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j].wait > 0) {
                grid[i][j].wait--;
            } else {
                if (grid[i][j].x < ROWS - 1 && grid[i + 1][j].speed == 0) {
                    grid[i][j].x++;
                    grid[i][j].y++;
                } else if (grid[i][j].y < COLS - 1 && grid[i][j + 1].speed == 0) {
                    grid[i][j].x++;
                    grid[i][j].y++;
                } else if (grid[i][j].x > 0 && grid[i - 1][j].speed == 0) {
                    grid[i][j].x--;
                    grid[i][j].y--;
                } else if (grid[i][j].y > 0 && grid[i][j - 1].speed == 0) {
                    grid[i][j].x--;
                    grid[i][j].y--;
                }
            }
        }
    }
}

//function to check if grid is in deadlock
int isDeadlocked(Cell grid[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (grid[i][j].speed == 0 && grid[i][j].wait == 0) {
                return 1;
            }
        }
    }
    return 0;
}

//main function
int main() {
    Cell grid[ROWS][COLS];
    int i, j;

    //initialize grid
    initGrid(grid);

    //print initial grid
    printf("Initial Grid:\n");
    printGrid(grid);

    //simulate traffic flow
    while (1) {
        moveCars(grid);
        printf("\n");
        system("clear");
        printf("Current Grid:\n");
        printGrid(grid);

        //check for deadlock
        if (isDeadlocked(grid)) {
            printf("\nDeadlock Detected!\n");
            break;
        }
    }

    return 0;
}