//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4
#define NUM_PAIRS 8

void initBoard(char board[ROWS][COLS]){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            board[i][j] = '*';
        }
    }
}

void placeCards(char board[ROWS][COLS], int numCards){
    int count = 0;
    int row, col;
    srand(time(NULL));
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(board[i][j] == '*'){
                do{
                    row = rand()%ROWS;
                    col = rand()%COLS;
                }while(board[row][col]!= '*');
                board[row][col] = (char)(count+'0');
                board[i][j] = (char)(count+'0');
                count++;
            }
        }
    }
}

int checkWin(char board[ROWS][COLS]){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            if(board[i][j] == '*'){
                return 0;
            }
        }
    }
    return 1;
}

void displayBoard(char board[ROWS][COLS]){
    for(int i=0;i<ROWS;i++){
        for(int j=0;j<COLS;j++){
            printf("%c ",board[i][j]);
        }
        printf("\n");
    }
}

int main(){
    char board[ROWS][COLS];
    initBoard(board);
    placeCards(board,NUM_PAIRS);
    int player = 1;
    int moves = 0;
    while(1){
        system("clear");
        printf("Player %d's turn\n",player);
        displayBoard(board);
        int choice;
        scanf("%d",&choice);
        if(choice<1 || choice>ROWS*COLS){
            printf("Invalid choice\n");
            continue;
        }
        char card = board[choice/COLS][choice%COLS];
        if(card == '*'){
            printf("You lose\n");
            break;
        }
        if(card!= (char)(player+'0')){
            printf("Not your card\n");
        }else{
            board[choice/COLS][choice%COLS] = '*';
            if(checkWin(board)){
                printf("You win\n");
                break;
            }
            player++;
            if(player>2){
                player = 1;
            }
            moves++;
        }
    }
    return 0;
}