//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75
#define MAX_CALLS 90

void initialize_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]);
void print_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]);
void draw_numbers(int drawn[], int size);
int check_bingo(int card[BINGO_SIZE][BINGO_SIZE], int drawn[], int size);
void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number);
int contains(int arr[], int size, int number);

int main() {
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    int drawn_numbers[MAX_CALLS];
    int i, draw_size = 0;

    // Initialize random seed
    srand(time(NULL));

    // Initialize and print bingo card
    initialize_bingo_card(bingo_card);
    printf("Your Bingo Card:\n");
    print_bingo_card(bingo_card);

    // Draw numbers and check for Bingo
    while (draw_size < MAX_CALLS) {
        draw_numbers(drawn_numbers, draw_size + 1);
        int drawn_number = drawn_numbers[draw_size];
        printf("Number drawn: %d\n", drawn_number);
        
        mark_number(bingo_card, drawn_number);
        
        if (check_bingo(bingo_card, drawn_numbers, draw_size + 1)) {
            printf("Bingo! You've won!\n");
            print_bingo_card(bingo_card);
            break;
        }
        draw_size++;
        sleep(1);
    }

    if (draw_size >= MAX_CALLS) {
        printf("Game over! The maximum number of calls have been made.\n");
    }

    return 0;
}

void initialize_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers_used[MAX_NUMBER] = {0};
    for (int j = 0; j < BINGO_SIZE; j++) {
        for (int i = 0; i < BINGO_SIZE; i++) {
            int num;
            do {
                num = (rand() % MAX_NUMBER) + 1;
            } while (contains(numbers_used, MAX_NUMBER, num));
            numbers_used[num - 1] = 1; // Mark this number as used
            card[i][j] = num;
        }
    }
    card[2][2] = 0; // Free space
}

void print_bingo_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" *  ");
            } else {
                printf("%2d  ", card[i][j]);
            }
        }
        printf("\n");
    }
}

void draw_numbers(int drawn[], int size) {
    int num;
    do {
        num = (rand() % MAX_NUMBER) + 1;
    } while (contains(drawn, size, num));
    drawn[size] = num;
}

int check_bingo(int card[BINGO_SIZE][BINGO_SIZE], int drawn[], int size) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        int row_count = 0, col_count = 0;
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (contains(drawn, size, card[i][j])) {
                row_count++;
            }
            if (contains(drawn, size, card[j][i])) {
                col_count++;
            }
        }
        if (row_count == BINGO_SIZE || col_count == BINGO_SIZE) {
            return 1; // Bingo found
        }
    }

    // Check diagonals
    int diag1_count = 0, diag2_count = 0;
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (contains(drawn, size, card[i][i])) {
            diag1_count++;
        }
        if (contains(drawn, size, card[i][BINGO_SIZE - 1 - i])) {
            diag2_count++;
        }
    }
    return diag1_count == BINGO_SIZE || diag2_count == BINGO_SIZE;
}

void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark number as called
            }
        }
    }
}

int contains(int arr[], int size, int number) {
    for (int i = 0; i < size; i++) {
        if (arr[i] == number) {
            return 1;
        }
    }
    return 0;
}