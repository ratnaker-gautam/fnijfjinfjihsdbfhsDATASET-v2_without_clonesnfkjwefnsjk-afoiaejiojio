//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 5
#define MAX_NUM 75

typedef struct {
    int board[SIZE][SIZE];
    int marked[SIZE][SIZE];
} BingoCard;

void initialize_board(BingoCard *card);
void print_board(BingoCard *card);
int call_number(int *called_numbers, int num_called);
void mark_number(BingoCard *card, int number);
int check_win(BingoCard *card);
void play_bingo(BingoCard *card, int *called_numbers, int num_called, int round);

int main() {
    srand(time(NULL));

    BingoCard card;
    int called_numbers[MAX_NUM] = {0};
    int num_called = 0;

    initialize_board(&card);
    
    printf("Welcome to the Bingo Game!\n");
    print_board(&card);
    
    play_bingo(&card, called_numbers, num_called, 1);

    return 0;
}

void initialize_board(BingoCard *card) {
    int nums[MAX_NUM] = {0};

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            int number;
            do {
                number = (rand() % MAX_NUM) + 1;
            } while (nums[number - 1]);
            nums[number - 1] = 1;
            card->board[i][j] = number;
            card->marked[i][j] = 0;
        }
    }
    card->marked[SIZE / 2][SIZE / 2] = 1; // Free space
}

void print_board(BingoCard *card) {
    printf("Bingo Board:\n");
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card->marked[i][j])
                printf("[X] ");
            else
                printf("[%2d] ", card->board[i][j]);
        }
        printf("\n");
    }
}

int call_number(int *called_numbers, int num_called) {
    int number = rand() % MAX_NUM + 1;
    for (int i = 0; i < num_called; i++) {
        if (called_numbers[i] == number)
            return call_number(called_numbers, num_called); // calls recursively until a new number is found
    }
    called_numbers[num_called] = number;
    return number;
}

void mark_number(BingoCard *card, int number) {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (card->board[i][j] == number) {
                card->marked[i][j] = 1;
                return;
            }
        }
    }
}

int check_win(BingoCard *card) {
    for (int i = 0; i < SIZE; i++) {
        // Check rows
        int row_win = 1;
        for (int j = 0; j < SIZE; j++) {
            if (!card->marked[i][j]) {
                row_win = 0;
                break;
            }
        }
        if (row_win) return 1;

        // Check columns
        int col_win = 1;
        for (int j = 0; j < SIZE; j++) {
            if (!card->marked[j][i]) {
                col_win = 0;
                break;
            }
        }
        if (col_win) return 1;
    }

    // Check diagonals
    int diag_win1 = 1, diag_win2 = 1;
    for (int i = 0; i < SIZE; i++) {
        if (!card->marked[i][i]) diag_win1 = 0;
        if (!card->marked[i][SIZE - 1 - i]) diag_win2 = 0;
    }
    return diag_win1 || diag_win2;
}

void play_bingo(BingoCard *card, int *called_numbers, int num_called, int round) {
    if (num_called >= MAX_NUM) {
        printf("All numbers have been called, no winner!\n");
        return;
    }

    int number = call_number(called_numbers, num_called);
    printf("Round %d: Number drawn is %d\n", round, number);

    mark_number(card, number);
    print_board(card);

    if (check_win(card)) {
        printf("Bingo! You won on round %d!\n", round);
    } else {
        play_bingo(card, called_numbers, num_called + 1, round + 1); // Call next round
    }
}