//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLS 5
#define NUM_BINGO 75

void print_bingo_card(int card[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for(i = 0; i < NUM_ROWS; i++) {
        for(j = 0; j < NUM_COLS; j++) {
            printf("%d ", card[i][j]);
        }
        printf("\n");
    }
}

void generate_bingo_card(int card[NUM_ROWS][NUM_COLS]) {
    int i, j;
    for(i = 0; i < NUM_ROWS; i++) {
        for(j = 0; j < NUM_COLS; j++) {
            card[i][j] = rand() % NUM_BINGO + 1;
        }
    }
}

int check_bingo(int card[NUM_ROWS][NUM_COLS]) {
    int i, j, row, col;
    for(i = 0; i < NUM_ROWS; i++) {
        for(j = 0; j < NUM_COLS; j++) {
            if(card[i][j] == 0) {
                continue;
            }
            row = 0;
            col = 0;
            while(row < NUM_ROWS && col < NUM_COLS) {
                if(card[i][j] == card[row][col]) {
                    row++;
                    col++;
                } else {
                    row = 0;
                    col = 0;
                }
            }
            if(row == NUM_ROWS) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    int i, j, card[NUM_ROWS][NUM_COLS];
    srand(time(NULL));
    printf("Bingo Card:\n");
    generate_bingo_card(card);
    print_bingo_card(card);
    while(1) {
        printf("Press any key to generate a new card.\n");
        getchar();
        generate_bingo_card(card);
        print_bingo_card(card);
        if(check_bingo(card)) {
            printf("Congratulations! You have won Bingo!\n");
            break;
        }
    }
    return 0;
}