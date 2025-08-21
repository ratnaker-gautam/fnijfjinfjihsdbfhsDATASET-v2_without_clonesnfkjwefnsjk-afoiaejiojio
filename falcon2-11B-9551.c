//Falcon2-11B DATASET v1.0 Category: Tic Tac Toe AI ; Style: relaxed
#include <stdio.h>
#include <stdbool.h>

#define MAX_MOVES 9

typedef struct board{
    int board[3][3];
    int moves;
}board_t;

// Function to check if a move is valid or not
bool isValidMove(board_t* board, int row, int col){
    return row >= 0 && row < 3 && col >= 0 && col < 3 && board->board[row][col] == 0;
}

// Function to check if there is a winner or not
bool isWinner(board_t* board){
    if(board->board[0][0] == board->board[0][1] && board->board[0][1] == board->board[0][2] && board->board[0][2]!= 0)
        return true;
    if(board->board[1][0] == board->board[1][1] && board->board[1][1] == board->board[1][2] && board->board[1][2]!= 0)
        return true;
    if(board->board[2][0] == board->board[2][1] && board->board[2][1] == board->board[2][2] && board->board[2][2]!= 0)
        return true;
    if(board->board[0][0] == board->board[1][0] && board->board[1][0] == board->board[2][0] && board->board[2][0]!= 0)
        return true;
    if(board->board[0][1] == board->board[1][1] && board->board[1][1] == board->board[2][1] && board->board[2][1]!= 0)
        return true;
    if(board->board[0][2] == board->board[1][2] && board->board[1][2] == board->board[2][2] && board->board[2][2]!= 0)
        return true;
    if(board->board[0][0] == board->board[1][1] && board->board[1][1] == board->board[2][2] && board->board[2][2]!= 0)
        return true;
    if(board->board[0][2] == board->board[1][1] && board->board[1][1] == board->board[2][0] && board->board[2][0]!= 0)
        return true;
    return false;
}

// Function to check if the board is full or not
bool isBoardFull(board_t* board){
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(board->board[i][j] == 0)
                return false;
        }
    }
    return true;
}

// Function to find the best move for the AI
int minimax(board_t* board, bool isMax){
    int bestMove = -1;
    if(isMax)
        for(int i = 0; i < MAX_MOVES; i++){
            if(isValidMove(board, i/3, i%3)){
                board->board[i/3][i%3] = 1;
                if(isBoardFull(board) && isWinner(board))
                    return 1;
                if(!isMax){
                    int temp = minimax(board, false);
                    if(temp > bestMove)
                        bestMove = temp;
                }
                board->board[i/3][i%3] = 0;
            }
        }
    else
        for(int i = 0; i < MAX_MOVES; i++){
            if(isValidMove(board, i/3, i%3)){
                board->board[i/3][i%3] = -1;
                if(isBoardFull(board) && isWinner(board))
                    return -1;
                if(!isMax){
                    int temp = minimax(board, true);
                    if(temp < bestMove)
                        bestMove = temp;
                }
                board->board[i/3][i%3] = 0;
            }
        }
    return bestMove;
}

// Function to play the game
void playGame(board_t* board){
    int moves = 0;
    while(true){
        printf("Player 1's turn:\n");
        int row, col;
        scanf("%d %d", &row, &col);
        if(!isValidMove(board, row, col))
            printf("Invalid move.\n");
        else{
            board->board[row][col] = 1;
            moves++;
            if(isBoardFull(board) && isWinner(board)){
                printf("Player 1 wins!\n");
                break;
            }
            if(moves == MAX_MOVES){
                printf("Game Over, No Winner.\n");
                break;
            }
            int move = minimax(board, true);
            if(move == 1){
                printf("Player 1 wins!\n");
                break;
            }
            if(move == -1){
                printf("Player 2 wins!\n");
                break;
            }
            printf("Player 2's turn:\n");
            scanf("%d %d", &row, &col);
            if(!isValidMove(board, row, col))
                printf("Invalid move.\n");
            else{
                board->board[row][col] = -1;
                moves++;
                if(isBoardFull(board) && isWinner(board)){
                    printf("Player 2 wins!\n");
                    break;
                }
                if(moves == MAX_MOVES){
                    printf("Game Over, No Winner.\n");
                    break;
                }
                int temp = minimax(board, false);
                if(temp == 1){
                    printf("Player 1 wins!\n");
                    break;
                }
                if(temp == -1){
                    printf("Player 2 wins!\n");
                    break;
                }
            }
        }
    }
}

int main(){
    board_t board;
    board.board[0][0] = 0;
    board.board[0][1] = 0;
    board.board[0][2] = 0;
    board.board[1][0] = 0;
    board.board[1][1] = 0;
    board.board[1][2] = 0;
    board.board[2][0] = 0;
    board.board[2][1] = 0;
    board.board[2][2] = 0;
    board.moves = 0;
    playGame(&board);
    return 0;
}