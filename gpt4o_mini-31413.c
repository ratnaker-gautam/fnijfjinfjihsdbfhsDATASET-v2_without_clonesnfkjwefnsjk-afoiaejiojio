//GPT-4o-mini DATASET v1.0 Category: Tic Tac Toe AI ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

void printBoard(char board[SIZE][SIZE]);
int checkWin(char board[SIZE][SIZE]);
void playerMove(char board[SIZE][SIZE]);
void aiMove(char board[SIZE][SIZE]);
void clearScreen();
void welcomeMessage();

int main() {
    char board[SIZE][SIZE] = { {' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '} };
    int gameState = 0;
    srand(time(NULL));

    welcomeMessage();
    
    while (gameState == 0) {
        clearScreen();
        printBoard(board);
        
        playerMove(board);
        gameState = checkWin(board);
        if (gameState != 0) break;
        
        aiMove(board);
        gameState = checkWin(board);
    }
    
    clearScreen();
    printBoard(board);
    
    if (gameState == 1)
        printf("Congratulations, you won! 🎉 But Mr. TicTac will be back...\n");
    else if (gameState == 2)
        printf("It's a tie! 🤝 Mr. TicTac needs to practice more...\n");
    else
        printf("Oh no! Mr. TicTac has defeated you! 😱 Better luck next time!\n");
    
    return 0;
}

void printBoard(char board[SIZE][SIZE]) {
    printf("    0   1   2\n");
    for (int i = 0; i < SIZE; i++) {
        printf("  %d ", i);
        for (int j = 0; j < SIZE; j++) {
            printf(" %c ", board[i][j]);
            if (j < SIZE - 1) printf("|");
        }
        printf("\n");
        if (i < SIZE - 1) {
            printf("   ---|---|---\n");
        }
    }
    printf("\n");
}

int checkWin(char board[SIZE][SIZE]) {
    for (int i = 0; i < SIZE; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
            return (board[i][0] == 'X') ? 1 : 3;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' ')
            return (board[0][i] == 'X') ? 1 : 3;
    }
    
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
        return (board[0][0] == 'X') ? 1 : 3;
        
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
        return (board[0][2] == 'X') ? 1 : 3;

    for (int i = 0; i < SIZE * SIZE; i++) 
        if (board[i / SIZE][i % SIZE] == ' ') return 0;

    return 2; // Tie
}

void playerMove(char board[SIZE][SIZE]) {
    int x, y;
    do {
        printf("Enter your move (row and column): ");
        scanf("%d %d", &x, &y);
        if (x < 0 || x > 2 || y < 0 || y > 2 || board[x][y] != ' ') {
            printf("Invalid move! Mr. TicTac is shaking his head disapprovingly... 🤨\n");
            continue;
        }
        board[x][y] = 'X';
        break;
    } while (1);
}

void aiMove(char board[SIZE][SIZE]) {
    int x, y;
    printf("Mr. TicTac is thinking...\n");
    do {
        x = rand() % SIZE;
        y = rand() % SIZE;
    } while (board[x][y] != ' ');
    
    board[x][y] = 'O';
    printf("Mr. TicTac plays at (%d, %d) with great confidence! 💪\n", x, y);
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void welcomeMessage() {
    printf("Welcome to Tic Tac Toe! 🎮\n");
    printf("You are 'X', Mr. TicTac is 'O'. Let's get this party started!\n\n");
}