//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void generate_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]);
void print_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]);
void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number);
bool check_winner(int card[BINGO_SIZE][BINGO_SIZE]);
void call_numbers(int card[BINGO_SIZE][BINGO_SIZE]);

int main() {
    int bingo_card[BINGO_SIZE][BINGO_SIZE] = {0};
    char play_again = 'y';

    srand(time(NULL)); // Seed random number generator

    printf("Welcome to the Bingo Game!\n");

    while (play_again == 'y' || play_again == 'Y') {
        generate_bingo_card(bingo_card);
        print_bingo_card(bingo_card);
        call_numbers(bingo_card);

        printf("Do you want to play again? (y/n): ");
        scanf(" %c", &play_again);
    }

    printf("Thank you for playing Bingo!\n");
    return 0;
}

void generate_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER] = {0};
    int column, num, idx;

    // Generate Bingo Card with numbers
    for (column = 0; column < BINGO_SIZE; column++) {
        int start = column * 15 + 1;
        int end = start + 14;

        idx = 0;
        while (idx < BINGO_SIZE) {
            num = rand() % (end - start + 1) + start;
            if (numbers[num - 1] == 0) { // Check if the number is already used
                numbers[num - 1] = 1; // Mark as used
                card[idx][column] = num;
                idx++;
            }
        }
    }

    // Set the center space to be a free space
    card[2][2] = 0; // 0 indicates a free space
}

void print_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nYour Bingo Card:\n");
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%-2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark the number as called
            }
        }
    }
}

bool check_winner(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        bool row_win = true;
        bool col_win = true;

        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0) row_win = false;
            if (card[j][i] != 0) col_win = false;
        }

        if (row_win || col_win) return true;
    }

    // Check diagonals
    bool diag1_win = true, diag2_win = true;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0) diag1_win = false;
        if (card[i][BINGO_SIZE - i - 1] != 0) diag2_win = false;
    }

    return diag1_win || diag2_win;
}

void call_numbers(int card[BINGO_SIZE][BINGO_SIZE]) {
    int called_numbers[MAX_NUMBER] = {0};
    int count = 0;

    while (count < MAX_NUMBER) {
        int number = rand() % MAX_NUMBER + 1;

        if (!called_numbers[number - 1]) { // Check if already called
            called_numbers[number - 1] = 1;
            printf("Called Number: %d\n", number);
            mark_number(card, number);
            print_bingo_card(card);
            if (check_winner(card)) {
                printf("Congratulations! You have a Bingo!\n");
                return;
            }
            count++;
            sleep(1); // Delay for a moment to simulate calling numbers
        }
    }

    printf("All numbers called. No Bingo this time.\n");
}