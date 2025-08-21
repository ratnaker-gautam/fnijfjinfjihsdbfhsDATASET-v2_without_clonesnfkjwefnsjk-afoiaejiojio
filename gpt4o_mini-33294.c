//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]);
void print_card(int card[BINGO_SIZE][BINGO_SIZE]);
int draw_number(int drawn_numbers[], int count);
int check_bingo(int card[BINGO_SIZE][BINGO_SIZE], int drawn_numbers[], int count);

int main() {
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    int drawn_numbers[MAX_NUMBER] = {0};
    int round = 1, count = 0;
    int number;

    srand(time(NULL));

    initialize_card(bingo_card);
    printf("Welcome to the Bingo Game!\n");
    print_card(bingo_card);

    while (1) {
        printf("\nRound %d: Press Enter to draw a number...\n", round);
        getchar(); // Wait for user to press Enter

        number = draw_number(drawn_numbers, count);

        if (number == -1) {
            printf("All numbers have been drawn! Stopping the game.\n");
            break;
        }

        drawn_numbers[count++] = number;

        printf("Drawn Number: %d\n", number);
        printf("Drawn Numbers: ");
        for (int i = 0; i < count; ++i) {
            printf("%d ", drawn_numbers[i]);
        }
        printf("\n");

        if (check_bingo(bingo_card, drawn_numbers, count)) {
            printf("Congratulations! You've got Bingo!\n");
            break;
        } else {
            printf("No Bingo yet, keep playing!\n");
        }

        round++;
    }

    printf("Thank you for playing! Exiting game...\n");
    return 0;
}

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int i, j;
    int numbers_needed[BINGO_SIZE] = {0, 0, 0, 0, 0}; // Matrix to track numbers in each column

    // Populate the Bingo card with unique random numbers
    for (j = 0; j < BINGO_SIZE; j++) {
        int min = 1 + j * 15; // Define range for Bingo columns
        int max = min + 15;

        for (i = 0; i < BINGO_SIZE; i++) {
            int number;
            int unique;
            do {
                unique = 1;
                number = min + rand() % (max - min);
                for (int k = 0; k < i; k++) {
                    if (card[k][j] == number) {
                        unique = 0;
                        break;
                    }
                }
            } while (!unique);
            card[i][j] = number;
        }
    }

    card[2][2] = 0; // Free space in the center
}

void print_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0)
                printf(" *  ");
            else
                printf("%-3d ", card[i][j]);
        }
        printf("\n");
    }
}

int draw_number(int drawn_numbers[], int count) {
    if (count >= MAX_NUMBER) {
        return -1; // All numbers drawn
    }

    int number;
    int unique;
    
    do {
        unique = 1;
        number = 1 + rand() % MAX_NUMBER;

        for (int i = 0; i < count; i++) {
            if (drawn_numbers[i] == number) {
                unique = 0;
                break;
            }
        }
    } while (!unique);

    return number;
}

int check_bingo(int card[BINGO_SIZE][BINGO_SIZE], int drawn_numbers[], int count) {
    // Check rows and columns for Bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_check = 1;
        int col_check = 1;

        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] != 0 && !is_number_drawn(card[i][j], drawn_numbers, count)) {
                row_check = 0;
            }

            if (card[j][i] != 0 && !is_number_drawn(card[j][i], drawn_numbers, count)) {
                col_check = 0;
            }
        }

        if (row_check || col_check) {
            return 1; // Bingo found
        }
    }

    // Check diagonals
    int diag1_check = 1;
    int diag2_check = 1;

    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0 && !is_number_drawn(card[i][i], drawn_numbers, count)) {
            diag1_check = 0;
        }

        if (card[i][BINGO_SIZE - i - 1] != 0 && !is_number_drawn(card[i][BINGO_SIZE - i - 1], drawn_numbers, count)) {
            diag2_check = 0;
        }
    }

    return diag1_check || diag2_check;
}

int is_number_drawn(int number, int drawn_numbers[], int count) {
    for (int i = 0; i < count; i++) {
        if (drawn_numbers[i] == number) {
            return 1;
        }
    }
    return 0;
}