//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

// Function prototypes
void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]);
void print_card(int card[BINGO_SIZE][BINGO_SIZE]);
void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number);
int check_bingo(int card[BINGO_SIZE][BINGO_SIZE]);
void draw_number(int drawn[], int *index);
void print_drawn_numbers(int drawn[], int index);
void play_bingo();

int main() {
    // Seed random number generator
    srand(time(NULL));
    play_bingo();
    return 0;
}

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int range_start[5] = {1, 16, 31, 46, 61};
    int range_end[5] = {15, 30, 45, 60, 75};
    int num;

    // Initialize the card with unique random numbers
    for (int col = 0; col < BINGO_SIZE; col++) {
        int nums_in_column[15] = {0};
        for (int row = 0; row < BINGO_SIZE; row++) {
            num = rand() % (range_end[col] - range_start[col] + 1) + range_start[col];
            while (nums_in_column[num - range_start[col]] != 0) {
                num = rand() % (range_end[col] - range_start[col] + 1) + range_start[col];
            }
            nums_in_column[num - range_start[col]] = 1;
            card[row][col] = num;
        }
    }
    
    // Set the center space to 0 for free space
    card[2][2] = 0;
}

void print_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf(" B   I   N   G   O  \n");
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

void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int row = 0; row < BINGO_SIZE; row++) {
        for (int col = 0; col < BINGO_SIZE; col++) {
            if (card[row][col] == number) {
                card[row][col] = 0; // Mark it as drawn
            }
        }
    }
}

int check_bingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns for bingo
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 &&
            card[i][3] == 0 && card[i][4] == 0) {
            return 1; // Bingo in row
        }
        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 &&
            card[3][i] == 0 && card[4][i] == 0) {
            return 1; // Bingo in column
        }
    }
    
    // Check diagonals for bingo
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 &&
        card[3][3] == 0 && card[4][4] == 0) {
        return 1; // Bingo in diagonal
    }
    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 &&
        card[3][1] == 0 && card[4][0] == 0) {
        return 1; // Bingo in reverse diagonal
    }

    return 0; // No bingo yet
}

void draw_number(int drawn[], int *index) {
    int number;
    int unique = 0;

    while (!unique) {
        number = rand() % MAX_NUM + 1;
        unique = 1;
        for (int i = 0; i < *index; i++) {
            if (drawn[i] == number) {
                unique = 0; // Number already drawn
                break;
            }
        }
        if (unique) {
            drawn[(*index)++] = number;
        }
    }
}

void print_drawn_numbers(int drawn[], int index) {
    printf("Drawn numbers: ");
    for (int i = 0; i < index; i++) {
        printf("%d ", drawn[i]);
    }
    printf("\n");
}

void play_bingo() {
    int card[BINGO_SIZE][BINGO_SIZE];
    initialize_card(card);

    int drawn[MAX_NUM] = {0};
    int index = 0;
    int bingo = 0;

    printf("Welcome to Bingo!\n");
    print_card(card);
    printf("\n");

    while (!bingo) {
        draw_number(drawn, &index);
        print_drawn_numbers(drawn, index);
        mark_number(card, drawn[index - 1]);
        print_card(card);
        bingo = check_bingo(card);
        if (bingo) {
            printf("Bingo! You've won!\n");
        }
    }
}