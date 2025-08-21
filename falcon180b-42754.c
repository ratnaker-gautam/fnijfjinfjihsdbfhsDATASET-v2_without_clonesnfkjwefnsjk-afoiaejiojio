//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 5
#define COLS 5

#define NUM_BALLS 75

char balls[NUM_BALLS];
char card[ROWS][COLS];
int num_cards;

void generate_balls() {
    int i;
    for (i = 0; i < NUM_BALLS; i++) {
        balls[i] = 'B' + (i % 15);
    }
}

void generate_card() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            card[i][j] = balls[num_cards++];
        }
    }
}

void print_card(char card[ROWS][COLS]) {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            printf("%c ", card[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    generate_balls();

    printf("Welcome to Bingo!\n");
    printf("Please enter the number of cards you want to play with (1-5): ");
    scanf("%d", &num_cards);

    while (num_cards-- > 0) {
        generate_card();
        print_card(card);
        printf("\n");
    }

    return 0;
}