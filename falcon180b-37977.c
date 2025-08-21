//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_CALLS 75
#define MAX_BINGO_COMBINATIONS 10000

int numbers[MAX_NUMBERS];
int bingo_combinations[MAX_BINGO_COMBINATIONS][5];
int num_combinations = 0;

void generate_bingo_combinations() {
    int i, j;
    for (i = 0; i < MAX_BINGO_COMBINATIONS; i++) {
        for (j = 0; j < 5; j++) {
            numbers[j] = rand() % 75 + 1;
            bingo_combinations[i][j] = numbers[j];
        }
    }
}

int check_bingo(int combination[5]) {
    int i, j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < num_combinations; j++) {
            if (combination[i] == bingo_combinations[j][i]) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    generate_bingo_combinations();
    int num_calls = 0;
    int i, j;
    while (num_calls < MAX_CALLS) {
        printf("Bingo call: %d\n", num_calls + 1);
        int called_number = rand() % 75 + 1;
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                if (called_number == bingo_combinations[i][j]) {
                    printf("Match found in row %d, column %d\n", i + 1, j + 1);
                    if (num_combinations == MAX_BINGO_COMBINATIONS) {
                        printf("Bingo achieved!\n");
                    }
                }
            }
        }
        num_calls++;
    }
    return 0;
}