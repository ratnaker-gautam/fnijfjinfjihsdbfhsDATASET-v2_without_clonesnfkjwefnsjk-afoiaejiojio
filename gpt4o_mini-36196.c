//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define BINGO_SIZE 5
#define MAX_NUMBER 75
#define TRUE 1
#define FALSE 0

void generate_card(int card[BINGO_SIZE][BINGO_SIZE]);
void print_card(int card[BINGO_SIZE][BINGO_SIZE]);
void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number);
int check_bingo(int card[BINGO_SIZE][BINGO_SIZE]);
void draw_number(int *drawn_numbers, int *count);
void surrealist_bingo(int card[BINGO_SIZE][BINGO_SIZE]);

int main() {
    srand(time(NULL));
    
    int bingo_card[BINGO_SIZE][BINGO_SIZE];
    generate_card(bingo_card);
    
    printf("Welcome to the Surrealist Bingo!\n");
    print_card(bingo_card);
    
    surrealist_bingo(bingo_card);
    
    return 0;
}

void generate_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUMBER + 1] = {0};
    int i, j, num;

    for (i = 0; i < BINGO_SIZE; i++) {
        for (j = 0; j < BINGO_SIZE; j++) {
            if (j == 2 && i == 2) { // the center space is free
                card[i][j] = 0;
                continue;
            }

            do {
                num = rand() % (MAX_NUMBER) + 1; // Generate number between 1 and 75
            } while (numbers[num]); // Ensure uniqueness
            
            numbers[num] = 1; // Mark as used
            card[i][j] = num;
        }
    }
}

void print_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\n B   I   N   G   O\n");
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

void mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark as taken
            }
        }
    }
}

int check_bingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    // Check rows and columns
    for (int i = 0; i < BINGO_SIZE; i++) {
        if ((card[i][0] + card[i][1] + card[i][2] + card[i][3] + card[i][4]) == 0 ||
            (card[0][i] + card[1][i] + card[2][i] + card[3][i] + card[4][i]) == 0) {
            return TRUE;
        }
    }

    // Check diagonals
    if ((card[0][0] + card[1][1] + card[2][2] + card[3][3] + card[4][4]) == 0 ||
        (card[0][4] + card[1][3] + card[2][2] + card[3][1] + card[4][0]) == 0) {
        return TRUE;
    }

    return FALSE;
}

void draw_number(int *drawn_numbers, int *count) {
    int number;
    do {
        number = rand() % (MAX_NUMBER) + 1;
    } while (drawn_numbers[number]);
    
    drawn_numbers[number] = 1;
    (*count)++;
    printf("Drawn Number: %d\n", number);
}

void surrealist_bingo(int card[BINGO_SIZE][BINGO_SIZE]) {
    int drawn_numbers[MAX_NUMBER + 1] = {0};
    int count = 0, bingo = FALSE;

    while (!bingo && count < MAX_NUMBER) {
        draw_number(drawn_numbers, &count);
        mark_number(card, drawn_numbers[count]);
        
        buzzy_buzz(); // Surreal twist, imaginary function that buzzes
            
        print_card(card);
        
        bingo = check_bingo(card);
        if (bingo) {
            printf("BINGO! You've entered another dimension.\n");
        }
    }
}

void buzzy_buzz() {
    printf("The clock melts and the cards dance in the moonlight...\n");
    // Placeholder for a surreal function that alters reality
}