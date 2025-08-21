//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: safe
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define ROWS 10
#define COLS 10

//Structure for each cell
typedef struct cell{
    int row;
    int col;
    int count;
    int status;
}cell;

//Function to initialize the grid
void init_grid(cell grid[ROWS][COLS]){
    int i,j;
    for(i=0;i<ROWS;i++){
        for(j=0;j<COLS;j++){
            grid[i][j].row = i;
            grid[i][j].col = j;
            grid[i][j].count = 0;
            grid[i][j].status = 0;
        }
    }
}

//Function to print the grid
void print_grid(cell grid[ROWS][COLS]){
    int i,j;
    for(i=0;i<ROWS;i++){
        for(j=0;j<COLS;j++){
            printf("(%d,%d) ",grid[i][j].row,grid[i][j].col);
        }
        printf("\n");
    }
}

//Function to update the grid
void update_grid(cell grid[ROWS][COLS]){
    int i,j;
    for(i=0;i<ROWS;i++){
        for(j=0;j<COLS;j++){
            grid[i][j].count++;
            if(grid[i][j].count == 10){
                grid[i][j].status = 1;
            }
        }
    }
}

//Function to check for traffic jam
void check_traffic_jam(cell grid[ROWS][COLS]){
    int i,j;
    for(i=0;i<ROWS;i++){
        for(j=0;j<COLS;j++){
            if(grid[i][j].status == 1){
                printf("Traffic Jam at (%d,%d)\n",grid[i][j].row,grid[i][j].col);
            }
        }
    }
}

int main(){
    cell grid[ROWS][COLS];
    int i,j;

    //Initializing the grid
    init_grid(grid);

    //Printing the initial grid
    printf("Initial Grid:\n");
    print_grid(grid);

    //Updating the grid
    update_grid(grid);

    //Printing the updated grid
    printf("\nUpdated Grid:\n");
    print_grid(grid);

    //Checking for traffic jam
    check_traffic_jam(grid);

    return 0;
}