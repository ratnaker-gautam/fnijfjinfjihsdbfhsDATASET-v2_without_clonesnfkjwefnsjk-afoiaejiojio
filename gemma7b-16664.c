//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: scientific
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
    Node* head = newNode(0, 0);
    head->next = newNode(1, 0);
    head->next->next = newNode(2, 0);
    head->next->next->next = newNode(0, 1);
    head->next->next->next->next = newNode(1, 1);
    head->next->next->next->next->next = newNode(2, 1);
    head->next->next->next->next->next->next = newNode(0, 2);
    head->next->next->next->next->next->next->next = newNode(1, 2);
    head->next->next->next->next->next->next->next = newNode(2, 2);

    int turn = 0;
    char board[BOARD_SIZE][BOARD_SIZE] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};

    while (!isWon(head) && !isBoardFull(board)) {
        makeMove(board, head, turn);
        turn++;
    }

    if (isWon(head)) {
        printf("Player won!");
    } else if (isBoardFull(board)) {
        printf("Draw!");
    } else {
        printf("Error!");
    }
}

int isWon(Node* head) {
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++) {
        if (head->x == head->next->x && head->x == head->next->next->x) {
            return 1;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++) {
        if (head->y == head->next->y && head->y == head->next->next->y) {
            return 1;
        }
    }

    // Check diagonals
    if (head->x == head->next->y && head->x == head->next->next->y) {
        return 1;
    }

    return 0;
}

int isBoardFull(char** board) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }

    return 1;
}

void makeMove(char** board, Node* head, int turn) {
    // Get the move
    int move = getRandomMove(board);

    // Make the move
    board[head->x][head->y] = (turn % 2 == 0) ? 'X' : 'O';
}

int getRandomMove(char** board) {
    // Get a random move
    int move = rand() % (BOARD_SIZE * BOARD_SIZE);

    // If the move is invalid, get another move
    while (board[move / BOARD_SIZE][move % BOARD_SIZE] != ' ') {
        move = rand() % (BOARD_SIZE * BOARD_SIZE);
    }

    return move;
}

int main() {
    playGame();
    return 0;
}