//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 20
#define WIDTH 30
#define P 0.5
#define N 1000

typedef enum {
    EMPTY,
    FULL
} Cell;

void init(Cell (*grid)[HEIGHT]){
    int i, j;
    srand(time(NULL));
    for(i = 0; i < HEIGHT; i++){
        for(j = 0; j < WIDTH; j++){
            grid[i][j] = EMPTY;
        }
    }
    grid[0][0] = FULL;
}

int countAdjFull(Cell (*grid)[HEIGHT], int x, int y){
    int count = 0;
    if(x > 0 && grid[x-1][y] == FULL) count++;
    if(x < WIDTH-1 && grid[x+1][y] == FULL) count++;
    if(y > 0 && grid[x][y-1] == FULL) count++;
    if(y < HEIGHT-1 && grid[x][y+1] == FULL) count++;
    return count;
}

void percolate(Cell (*grid)[HEIGHT]){
    int i, j;
    for(i = 0; i < HEIGHT; i++){
        for(j = 0; j < WIDTH; j++){
            if(grid[i][j] == EMPTY){
                int adjFull = countAdjFull(grid, i, j);
                if(adjFull == 1){
                    grid[i][j] = FULL;
                }
            }
        }
    }
}

void printGrid(Cell (*grid)[HEIGHT]){
    int i, j;
    for(i = 0; i < HEIGHT; i++){
        for(j = 0; j < WIDTH; j++){
            printf("%c", grid[i][j] == EMPTY? '.' : '#');
        }
        printf("\n");
    }
}

int main(){
    Cell grid[HEIGHT][WIDTH];
    init(grid);
    percolate(grid);
    printf("Initial Grid:\n");
    printGrid(grid);
    printf("\n");
    for(int i = 0; i < N; i++){
        percolate(grid);
        printf("Grid after %d percolations:\n", i+1);
        printGrid(grid);
        printf("\n");
    }
    return 0;
}