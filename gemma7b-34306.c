//Gemma-7B DATASET v1.0 Category: Chess engine ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BOARD_SIZE 64

typedef struct Node {
    int move;
    struct Node* next;
} Node;

Node* createNode(int move) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->move = move;
    newNode->next = NULL;
    return newNode;
}

void playGame() {
    int board[MAX_BOARD_SIZE] = {0};
    int turn = 0;
    int move = 0;
    Node* movesList = NULL;

    // Initialize the board
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        board[i] = 0;
    }

    // Make the moves
    while (move != -1) {
        printf("Enter your move (e.g. e4, Nf3, etc.): ");
        scanf("%d", &move);

        // Add the move to the list
        Node* newNode = createNode(move);
        if (movesList == NULL) {
            movesList = newNode;
        } else {
            newNode->next = movesList;
            movesList = newNode;
        }

        // Make the move on the board
        board[move] = turn;

        // Change the turn
        turn = (turn == 0) ? 1 : 0;
    }

    // Print the final board
    for (int i = 0; i < MAX_BOARD_SIZE; i++) {
        printf("%d ", board[i]);
    }

    // Print the moves list
    printf("\nMoves list:");
    for (Node* current = movesList; current; current = current->next) {
        printf(" %d ", current->move);
    }
}

int main() {
    playGame();

    return 0;
}