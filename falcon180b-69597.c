//Falcon-180B DATASET v1.0 Category: Memory Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10

typedef struct {
    int value;
    int position;
} Card;

void initBoard(Card board[SIZE]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        board[i].value = i + 1;
        board[i].position = -1;
    }
}

void displayBoard(Card board[SIZE]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        if (board[i].position == -1) {
            printf("_");
        } else {
            printf("%d", board[i].value);
        }
        printf(" ");
    }
    printf("\n");
}

int match(Card a, Card b) {
    return a.value == b.value;
}

int main() {
    srand(time(0));
    Card board[SIZE];
    initBoard(board);
    int matches = 0;
    while (matches < SIZE * 2) {
        int i = rand() % SIZE;
        int j = rand() % SIZE;
        while (match(board[i], board[j])) {
            i = rand() % SIZE;
            j = rand() % SIZE;
        }
        if (board[i].position == -1 && board[j].position == -1) {
            board[i].position = j;
            board[j].position = i;
            matches++;
        }
    }
    displayBoard(board);
    int choice;
    while (choice!= 0 && choice!= 1) {
        printf("Do you want to play again? (0: No, 1: Yes) ");
        scanf("%d", &choice);
    }
    return 0;
}