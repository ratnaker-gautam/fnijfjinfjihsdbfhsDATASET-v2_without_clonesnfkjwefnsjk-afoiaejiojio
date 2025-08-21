//GPT-4o-mini DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define BINGO_SIZE 5
#define MAX_NUM 75

void shuffle(int *array, size_t n) {
    if (n > 1) {
        for (size_t i = 0; i < n - 1; i++) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

void generate_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    int numbers[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        numbers[i] = i + 1;
    }
    shuffle(numbers, MAX_NUM);
    
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            card[i][j] = numbers[i * BINGO_SIZE + j];
        }
    }
    card[2][2] = 0; // Free space
}

void print_card(int card[BINGO_SIZE][BINGO_SIZE]) {
    printf("\nB   I   N   G   O\n");
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == 0) {
                printf(" * ");
            } else {
                printf("%2d ", card[i][j]);
            }
            printf(" | ");
        }
        printf("\n");
    }
    printf("\n");
}

bool mark_number(int card[BINGO_SIZE][BINGO_SIZE], int number) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        for (int j = 0; j < BINGO_SIZE; j++) {
            if (card[i][j] == number) {
                card[i][j] = 0; // Mark as called
                return true;
            }
        }
    }
    return false;
}

bool check_winner(int card[BINGO_SIZE][BINGO_SIZE]) {
    for (int i = 0; i < BINGO_SIZE; i++) {
        if (card[i][0] == 0 && card[i][1] == 0 && card[i][2] == 0 && 
            card[i][3] == 0 && card[i][4] == 0) return true; // Row

        if (card[0][i] == 0 && card[1][i] == 0 && card[2][i] == 0 && 
            card[3][i] == 0 && card[4][i] == 0) return true; // Column
    }
    
    if (card[0][0] == 0 && card[1][1] == 0 && card[2][2] == 0 && 
        card[3][3] == 0 && card[4][4] == 0) return true; // Diagonal

    if (card[0][4] == 0 && card[1][3] == 0 && card[2][2] == 0 && 
        card[3][1] == 0 && card[4][0] == 0) return true; // Other diagonal

    return false;
}

int main() {
    srand(time(NULL));
    int card[BINGO_SIZE][BINGO_SIZE] = {0};
    
    generate_card(card);
    print_card(card);
    
    int called_numbers[MAX_NUM] = {0};
    int call_count = 0;
    bool winner = false;
    
    while (!winner && call_count < MAX_NUM) {
        int number = rand() % MAX_NUM + 1;
        if (called_numbers[number - 1] == 0) {
            called_numbers[number - 1] = 1;
            printf("Number called: %d\n", number);
            if (mark_number(card, number)) {
                print_card(card);
                winner = check_winner(card);
                if (winner) {
                    printf("BINGO! You have won!\n");
                }
            } else {
                printf("Number %d was not on the card.\n", number);
            }
            call_count++;
            sleep(1); // Pause for a second before the next call
        }
    }
    
    if (call_count == MAX_NUM && !winner) {
        printf("No more numbers left. No winner!\n");
    }
    
    return 0;
}