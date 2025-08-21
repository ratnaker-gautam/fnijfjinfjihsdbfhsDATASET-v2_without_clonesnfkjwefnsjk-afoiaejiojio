//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

void initialize_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int column_ranges[5][2] = {{1, 15}, {16, 30}, {31, 45}, {46, 60}, {61, 75}};
    int numbers[BINGO_SIZE];
    
    for (int col = 0; col < BINGO_SIZE; col++) {
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (row == 2 && col == 2) {
                card[row][col] = 0; // Free space in the center
            } else {
                int number;
                int is_unique;

                do {
                    is_unique = 1;
                    number = rand() % (column_ranges[col][1] - column_ranges[col][0] + 1) + column_ranges[col][0];
                    for (int i = 0; i < row; i++) {
                        if (card[i][col] == number) {
                            is_unique = 0;
                            break;
                        }
                    }
                } while (!is_unique);
                
                card[row][col] = number;
            }
        }
    }
}

void print_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n B   I   N   G   O\n");
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[row][col]);
            }
        }
        printf("\n");
    }
}

void draw_number(int *drawn_numbers, int *drawn_count) {
    int number;
    int is_unique;

    do {
        is_unique = 1;
        number = rand() % MAX_NUMBER + 1;
        for (int i = 0; i < *drawn_count; i++) {
            if (drawn_numbers[i] == number) {
                is_unique = 0;
                break;
            }
        }
    } while (!is_unique);

    drawn_numbers[*drawn_count] = number;
    (*drawn_count)++;
    printf("Number drawn: %d\n", number);
}

int check_bingo(int card[BINGO_SIZE][BINGO_SIZE], int drawn_numbers[], int drawn_count) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        int row_complete = 1;
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] != 0 && !is_in_array(card[row][col], drawn_numbers, drawn_count)) {
                row_complete = 0;
                break;
            }
        }
        if (row_complete) return 1;
    }

    for (int col = 0; col < BINGO_SIZE; col++) {
        int col_complete = 1;
        for (int row = 0; row < BINGO_SIZE; row++) {
            if (card[row][col] != 0 && !is_in_array(card[row][col], drawn_numbers, drawn_count)) {
                col_complete = 0;
                break;
            }
        }
        if (col_complete) return 1;
    }

    int diag1_complete = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][i] != 0 && !is_in_array(card[i][i], drawn_numbers, drawn_count)) {
            diag1_complete = 0;
            break;
        }
    }
    if (diag1_complete) return 1;

    int diag2_complete = 1;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][BINGO_SIZE - 1 - i] != 0 && !is_in_array(card[i][BINGO_SIZE - 1 - i], drawn_numbers, drawn_count)) {
            diag2_complete = 0;
            break;
        }
    }
    if (diag2_complete) return 1;

    return 0;
}

int is_in_array(int num, int arr[], int size) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == num) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    int bingo_card[BINGO_SIZE][BINGO_SIZE] = {{0}};
    int drawn_numbers[MAX_NUMBER] = {0};
    int drawn_count = 0;

    initialize_bingo_card(bingo_card);
    print_bingo_card(bingo_card);

    while (1) {
        draw_number(drawn_numbers, &drawn_count);
        print_bingo_card(bingo_card);

        if (check_bingo(bingo_card, drawn_numbers, drawn_count)) {
            printf("BINGO! You have a winning card!\n");
            break;
        }

        // Delay for a moment before drawing the next number
        printf("Press Enter to continue...\n");
        getchar();
    }
    return 0;
}