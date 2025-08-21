//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 3

typedef struct Node {
    int x, y;
    struct Node* next;
} Node;

Node* newNode(int x, int y) {
    Node* newNode = malloc(sizeof(Node));
    newNode->x = x;
    newNode->y = y;
    newNode->next = NULL;
    return newNode;
}

void playGame() {
    int board[BOARD_SIZE][BOARD_SIZE] = {{0, 0, 0},
                                 {0, 0, 0},
                                 {0, 0, 0}};

    Node* head = newNode(0, 0);
    head->next = newNode(1, 0);
    head->next->next = newNode(2, 0);
    head->next->next->next = newNode(0, 1);
    head->next->next->next->next = newNode(1, 1);
    head->next->next->next->next->next = newNode(2, 1);
    head->next->next->next->next->next->next = newNode(0, 2);
    head->next->next->next->next->next->next->next = newNode(1, 2);
    head->next->next->next->next->next->next->next->next = newNode(2, 2);

    int player = 1;
    char symbol = 'X';

    while (!checkWin(board, head) && board[2][2] == 0) {
        // Get the player's move
        int x, y;
        printf("Enter your move (x, y): ");
        scanf("%d %d", &x, &y);

        // Validate the move
        if (x < 0 || x >= BOARD_SIZE || y < 0 || y >= BOARD_SIZE) {
            printf("Invalid move.\n");
            continue;
        }

        // Place the move
        board[x][y] = player;

        // Update the head of the linked list
        head = updateHead(board, head, x, y);

        // Switch player
        player = (player == 1) ? 2 : 1;
        symbol = (player == 1) ? 'X' : 'O';
    }

    // Check if the player won or it was a draw
    if (checkWin(board, head)) {
        printf("Congratulations! You won!\n");
    } else if (board[2][2] == 0) {
        printf("It's a draw.\n");
    }
}

int checkWin(int board[BOARD_SIZE][BOARD_SIZE], Node* head) {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] != 0) {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] != 0) {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0) {
        return 1;
    }

    // Check if the board is full
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (board[r][c] == 0) {
                return 0;
            }
        }
    }

    // No win or draw
    return -1;
}

void updateHead(int board[BOARD_SIZE][BOARD_SIZE], Node* head, int x, int y) {
    // Update the move in the board
    board[x][y] = head->x;
    board[x][y] = head->y;

    // Update the head of the linked list
    head->x = x;
    head->y = y;

    // Move the head to the next node
    if (head->next) {
        head = head->next;
    }

    return head;
}

int main() {
    playGame();

    return 0;
}