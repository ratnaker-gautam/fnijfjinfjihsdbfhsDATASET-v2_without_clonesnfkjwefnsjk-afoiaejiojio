//Falcon-180B DATASET v1.0 Category: Game of Life ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 30

void init_board(int board[ROWS][COLS]){
    int i, j;
    for(i=0; i<ROWS; i++){
        for(j=0; j<COLS; j++){
            board[i][j] = 0;
        }
    }
}

void print_board(int board[ROWS][COLS]){
    int i, j;
    for(i=0; i<ROWS; i++){
        for(j=0; j<COLS; j++){
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
}

void next_generation(int board[ROWS][COLS]){
    int new_board[ROWS][COLS];
    int i, j;

    for(i=0; i<ROWS; i++){
        for(j=0; j<COLS; j++){
            int live_neighbours = 0;

            if(i>0 && board[i-1][j] == 1)
                live_neighbours++;

            if(i<ROWS-1 && board[i+1][j] == 1)
                live_neighbours++;

            if(j>0 && board[i][j-1] == 1)
                live_neighbours++;

            if(j<COLS-1 && board[i][j+1] == 1)
                live_neighbours++;

            if(live_neighbours == 3)
                new_board[i][j] = 1;
            else if(live_neighbours == 2 && board[i][j] == 1)
                new_board[i][j] = 1;
            else
                new_board[i][j] = 0;
        }
    }

    for(i=0; i<ROWS; i++){
        for(j=0; j<COLS; j++){
            board[i][j] = new_board[i][j];
        }
    }
}

int main(){
    srand(time(NULL));
    int board[ROWS][COLS];
    init_board(board);

    int x, y;
    printf("Enter starting coordinates: ");
    scanf("%d %d", &x, &y);

    board[y][x] = 1;

    while(1){
        print_board(board);
        next_generation(board);
    }

    return 0;
}