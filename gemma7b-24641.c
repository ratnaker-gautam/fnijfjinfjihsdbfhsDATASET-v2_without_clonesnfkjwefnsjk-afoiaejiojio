//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

Node* InsertAtTail(Node* head, int x, int y) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    return head;
}

void PlayTicTacToe() {
    // Create the game board
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                 {0, 0, 0},
                                 {0, 0, 0}};

    // Create the move list
    Node* moveList = NULL;

    // Player's turn
    int playerTurn = 1;

    // Game loop
    while (!IsGameOver(board, moveList)) {
        // Get the player's move
        int x, y;
        GetMove(&x, &y);

        // Check if the move is valid
        if (!IsValidMove(board, moveList, x, y)) {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        board[x][y] = playerTurn;

        // Insert the move into the list
        InsertAtTail(moveList, x, y);

        // Switch turns
        playerTurn *= -1;
    }

    // Game over
    printf("Game over!\n");

    // Print the winner
    PrintWinner(board, moveList);
}

int IsGameOver(int** board, Node* moveList) {
    // Check if the player has won
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != 0) {
            return 1;
        }
    }

    // Check if the player has won in a column
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (board[j][0] == board[j][1] && board[j][0] == board[j][2] && board[j][0] != 0) {
            return 1;
        }
    }

    // Check if the player has won in a diagonal
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0) {
        return 1;
    }

    // If all moves have been made and there is no winner, the game is a draw
    return 2;
}

void GetMove(int* x, int* y) {
    // Get the player's move
    printf("Enter your move (x, y): ");
    scanf("%d %d", x, y);
}

void IsValidMove(int** board, Node* moveList, int x, int y) {
    // Check if the move is within the board bounds
    if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
        return 0;
    }

    // Check if the move has already been made
    for (Node* move = moveList; move; move = move->next) {
        if (move->x == x && move->y == y) {
            return 0;
        }
    }

    // Check if the move is valid
    return 1;
}

void PrintWinner(int** board, Node* moveList) {
    // Print the winner
    for (Node* move = moveList; move; move = move->next) {
        board[move->x][move->y] = 3;
    }

    printf("The winner is: ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            printf("%d ", board[i][j]);
        }

        printf("\n");
    }
}

int main() {
    PlayTicTacToe();

    return 0;
}