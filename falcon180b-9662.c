//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: beginner-friendly
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 9

int main() {
    int board[SIZE][SIZE];
    int i, j, k, num, row, col, start_time, end_time;
    char str[10];
    srand(time(NULL));
    
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            board[i][j] = rand()%9+1;
        }
    }
    
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }
    
    printf("\n");
    
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            if(board[i][j] == 0) {
                row = i;
                col = j;
                break;
            }
        }
    }
    
    while(1) {
        num = rand()%9+1;
        if(num!= board[row][col]) {
            board[row][col] = num;
            printf("\n%d", board[row][col]);
            break;
        }
    }
    
    for(i=0; i<SIZE; i++) {
        for(j=0; j<SIZE; j++) {
            if(board[i][j] == 0) {
                start_time = clock();
                for(k=1; k<=9; k++) {
                    if(check(board, i, j, k)) {
                        board[i][j] = k;
                        end_time = clock();
                        printf("\n%d", board[i][j]);
                        break;
                    }
                }
                if(k == 10) {
                    printf("\n");
                    exit(0);
                }
                printf("\n%d", board[i][j]);
                end_time = clock() - start_time;
                printf("\nTime taken: %d microseconds\n", end_time);
            }
        }
    }
    
    return 0;
}

int check(int board[SIZE][SIZE], int row, int col, int num) {
    int i, j;
    
    if(row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[row][col] == 0) {
        board[row][col] = num;
        
        for(i=0; i<SIZE; i++) {
            if(i == row)
                continue;
            for(j=0; j<SIZE; j++) {
                if(j == col || board[i][j] == num)
                    return 0;
            }
        }
        
        return 1;
    }
    
    return 0;
}