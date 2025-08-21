//GPT-4o-mini DATASET v1.0 Category: Chess AI ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 8
#define EMPTY ' '
#define PAWN 'P'
#define ROOK 'R'
#define KNIGHT 'N'
#define BISHOP 'B'
#define QUEEN 'Q'
#define KING 'K'

void initializeBoard(char board[SIZE][SIZE]);
void printBoard(char board[SIZE][SIZE]);
bool isValidMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol);
void makeMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol);
bool isGameOver(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);

int main() {
    char board[SIZE][SIZE];
    initializeBoard(board);
    int startRow, startCol, endRow, endCol;
    printf("Welcome to the Chess Game!\n");

    while (!isGameOver(board)) {
        printBoard(board);
        printf("Enter your move (e.g., 'e2 e4' or '-1 -1' to quit): ");
        char input[10];
        scanf("%s", input);
        
        if (strcmp(input, "-1") == 0) {
            printf("Exiting game. Thank you for playing!\n");
            break;
        }

        startCol = input[0] - 'a';
        startRow = SIZE - (input[1] - '1') - 1;

        scanf("%s", input);
        endCol = input[0] - 'a';
        endRow = SIZE - (input[1] - '1') - 1;

        if (isValidMove(board, startRow, startCol, endRow, endCol)) {
            makeMove(board, startRow, startCol, endRow, endCol);
            printf("You made your move!\n");

            if (isGameOver(board)) {
                printBoard(board);
                printf("Game Over! You win!\n");
                break;
            }

            aiMove(board);
            if (isGameOver(board)) {
                printBoard(board);
                printf("Game Over! AI wins!\n");
                break;
            }
        } else {
            printf("Invalid move! Try again.\n");
        }
    }

    return 0;
}

void initializeBoard(char board[SIZE][SIZE]) {
    memset(board, EMPTY, sizeof(char) * SIZE * SIZE);
    board[0][0] = board[0][7] = ROOK;
    board[0][1] = board[0][6] = KNIGHT;
    board[0][2] = board[0][5] = BISHOP;
    board[0][3] = QUEEN;
    board[0][4] = KING;
    for (int i = 0; i < SIZE; i++)
        board[1][i] = PAWN;

    board[7][0] = board[7][7] = ROOK;
    board[7][1] = board[7][6] = KNIGHT;
    board[7][2] = board[7][5] = BISHOP;
    board[7][3] = QUEEN;
    board[7][4] = KING;
    for (int i = 0; i < SIZE; i++)
        board[6][i] = PAWN;
}

void printBoard(char board[SIZE][SIZE]) {
    printf("\n  a b c d e f g h\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", SIZE - i);
        for (int j = 0; j < SIZE; j++) {
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
}

bool isValidMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol) {
    if (startRow < 0 || startRow >= SIZE || startCol < 0 || startCol >= SIZE ||
        endRow < 0 || endRow >= SIZE || endCol < 0 || endCol >= SIZE)
        return false;
    if (board[startRow][startCol] == EMPTY)
        return false;
    if (board[endRow][endCol] != EMPTY && 
        (board[startRow][startCol] == board[endRow][endCol] || 
         (board[startRow][startCol] == PAWN && (endRow > startRow))))
        return false; // pawns can only capture diagonally

    // Here we simplify valid move checks. In real scenario, check specific rules for each piece
    return true;
}

void makeMove(char board[SIZE][SIZE], int startRow, int startCol, int endRow, int endCol) {
    board[endRow][endCol] = board[startRow][startCol];
    board[startRow][startCol] = EMPTY;
}

bool isGameOver(char board[SIZE][SIZE]) {
    // This is a simplification! A true implementation would check for both player's kings.
    if (board[0][4] == EMPTY || board[7][4] == EMPTY) 
        return true;
    return false;
}

void aiMove(char board[SIZE][SIZE]) {
    int startRow, startCol, endRow, endCol;
    srand(time(NULL));

    do {
        startRow = rand() % SIZE;
        startCol = rand() % SIZE;
        endRow = rand() % SIZE;
        endCol = rand() % SIZE;
    } while (!isValidMove(board, startRow, startCol, endRow, endCol) || board[startRow][startCol] == EMPTY);

    makeMove(board, startRow, startCol, endRow, endCol);
    printf("AI made a move from %c%d to %c%d\n", startCol + 'a', SIZE - startRow, endCol + 'a', SIZE - endRow);
}