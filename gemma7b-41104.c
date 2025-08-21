//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 3

typedef struct Node {
    int row, col;
    struct Node* next;
} Node;

Node* insertNode(Node* head, int row, int col) {
    Node* newNode = malloc(sizeof(struct Node));
    newNode->row = row;
    newNode->col = col;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        head->next = newNode;
    }

    return head;
}

int checkWin(Node* head) {
    // Check rows
    for (int r = 0; r < BOARD_SIZE; r++) {
        Node* current = head;
        int winningRow = -1;
        while (current) {
            if (current->row == r && winningRow == -1) {
                winningRow = current->row;
            }
            current = current->next;
        }

        if (winningRow != -1) {
            return winningRow;
        }
    }

    // Check columns
    for (int c = 0; c < BOARD_SIZE; c++) {
        Node* current = head;
        int winningCol = -1;
        while (current) {
            if (current->col == c && winningCol == -1) {
                winningCol = current->col;
            }
            current = current->next;
        }

        if (winningCol != -1) {
            return winningCol;
        }
    }

    // Check diagonals
    Node* current = head;
    int winningDiag = -1;
    while (current) {
        if (current->row == current->col && winningDiag == -1) {
            winningDiag = current->row;
        }
        current = current->next;
    }

    if (winningDiag != -1) {
        return winningDiag;
    }

    return -1;
}

int main() {
    Node* head = NULL;

    // Play the game
    int gameWon = checkWin(head);

    // Check if the game was won
    if (gameWon != -1) {
        printf("Game won by player %d!", gameWon);
    } else {
        printf("It's a draw!");
    }

    return 0;
}