//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75

// Function declarations
void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]);
void print_card(int card[BINGO_SIZE][BINGO_SIZE]);
void generate_bingo_numbers(int numbers[MAX_NUMBER]);
void draw_number(int *ball, bool *drawn);
bool is_bingo(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]);

int main() {
    int card[BINGO_SIZE][BINGO_SIZE];
    bool marked[BINGO_SIZE][BINGO_SIZE] = {false};
    int drawn_numbers[MAX_NUMBER] = {0};
    int ball = -1;
    int count = 0;

    srand(time(NULL)); // Seed for random number generation
    initialize_card(card);
    generate_bingo_numbers(drawn_numbers);

    printf("Welcome to the Peaceful Bingo Simulator!\n");
    printf("Here is your Bingo card:\n");
    print_card(card);

    while (true) {
        draw_number(&ball, drawn_numbers);
        if (ball == -1) {
            printf("All numbers have been drawn! Thank you for playing!\n");
            break;
        }

        printf("The drawn number is: %d\n", ball);
        for (int i = 0; i < BINGO_SIZE; i++) {
            for (int j = 0; j < BINGO_SIZE; j++) {
                if (card[i][j] == ball) {
                    marked[i][j] = true;
                }
            }
        }

        printf("\nYour marked Bingo card:\n");
        print_card(card);

        if (is_bingo(card, marked)) {
            printf("\nCongratulations! You have Bingo!\n");
            break;
        }

        count++;
        if (count >= MAX_NUMBER) {
            printf("You have drawn all the numbers, but no Bingo yet! Better luck next time!\n");
            break;
        }

        printf("Press Enter to draw the next number...\n");
        getchar(); // Pause for the user to press Enter
    }

    return 0;
}

void initialize_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int columns[BINGO_SIZE][15] = {0};
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < 15; j++) {
            columns[i][j] = j + 1 + (i * 15);
        }
    }

    for (int i = 0; i < BINGO_SIZE; i++) {
        int random_indexes[5];
        for (int j = 0; j < 5; j++) {
            random_indexes[j] = j;
        }

        for (int j = 0; j < 5; j++) {
            int rand_index = rand() % (5 - j) + j;
            int temp = random_indexes[j];
            random_indexes[j] = random_indexes[rand_index];
            random_indexes[rand_index] = temp;
        }

        for (int j = 0; j < BINGO_SIZE; j++) {
            card[j][i] = columns[i][random_indexes[j]]; // Fill the card with unique values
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
                printf("%2d  ", card[i][j]);
        }
        printf("\n");
    }
}

void generate_bingo_numbers(int numbers[MAX_NUMBER]) {
    for (int i = 0; i < MAX_NUMBER; i++) {
        numbers[i] = i + 1;
    }
    for (int i = MAX_NUMBER - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }
}

void draw_number(int *ball, bool *drawn) {
    static int index = 0;

    if (index < MAX_NUMBER) {
        *ball = drawn[index];
        index++;
    } else {
        *ball = -1;
    }
}

bool is_bingo(int card[BINGO_SIZE][BINGO_SIZE], bool marked[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (marked[i][0] && marked[i][1] && marked[i][2] && marked[i][3] && marked[i][4])
            return true; // Check for horizontal win
    }

    for (int i = 0; i < BINGO_SIZE; i++) {
        if (marked[0][i] && marked[1][i] && marked[2][i] && marked[3][i] && marked[4][i])
            return true; // Check for vertical win
    }

    if (marked[0][0] && marked[1][1] && marked[2][2] && marked[3][3] && marked[4][4])
        return true; // Check for diagonal win from top-left to bottom-right

    if (marked[0][4] && marked[1][3] && marked[2][2] && marked[3][1] && marked[4][0])
        return true; // Check for diagonal win from top-right to bottom-left

    return false; // No Bingo
}