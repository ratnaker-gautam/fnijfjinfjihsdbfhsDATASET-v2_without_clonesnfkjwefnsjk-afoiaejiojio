//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BOARD_SIZE 4
#define NUM_PAIRS 8
#define CARD_SIZE (BOARD_SIZE * BOARD_SIZE) / 2

typedef struct {
    int value;
    char symbol;
} Card;

Card memory_board[CARD_SIZE];
int face_up[CARD_SIZE];
int selected[2];
int moves = 0;

void init_board(void) {
    srand(time(NULL));
    int i;

    for (i = 0; i < CARD_SIZE; i++) {
        memory_board[i].value = i;
        memory_board[i].symbol = (i % 2) ? 'X' : 'O';
        face_up[i] = 0;
    }

    for (i = 0; i < CARD_SIZE; i += 2) {
        swap(&memory_board[i].symbol, &memory_board[i + 1].symbol);
    }
}

void display_board(void) {
    int i, j;

    printf("  ");
    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
    }
    printf("\n");

    for (i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i);
        for (j = i * BOARD_SIZE; j < (i + 1) * BOARD_SIZE; j++) {
            printf(" %c ", face_up[j] ? memory_board[j].symbol : '?');
        }
        printf("\n");
    }
}

void flip_card(int pos) {
    if (face_up[pos] || selected[0] == pos || selected[1] == pos) {
        return;
    }

    face_up[pos] = 1;
    selected[moves % 2] = pos;
    moves++;
}

int check_win(void) {
    int i;

    for (i = 0; i < CARD_SIZE - 1; i += 2) {
        if (memory_board[i].value != memory_board[i + 1].value) {
            return 0;
        }
    }

    return 1;
}

void swap(void *a, void *b) {
    char temp;

    temp = *((char *) a);
    *((char *) a) = *((char *) b);
    *((char *) b) = temp;
}

int main(void) {
    int i;

    init_board();

    while (!check_win()) {
        display_board();

        printf("Enter the position of the card to flip (row column): ");
        scanf("%d%d", &i, &i);
        flip_card(i * BOARD_SIZE + i % BOARD_SIZE);

        if (moves % 2 == 0) {
            printf("Player 1's turn.\n");
        } else {
            printf("Player 2's turn.\n");
        }
    }

    printf("Congratulations! You've won the game!\n");

    return 0;
}