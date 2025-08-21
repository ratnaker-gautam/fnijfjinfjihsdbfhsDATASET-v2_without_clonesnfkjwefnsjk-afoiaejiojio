//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BALLS 75
#define NUM_CARDS 5

typedef struct {
    int numbers[5][5];
    int marked[5][5];
} card;

void generate_balls(int balls[]) {
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i] = i + 1;
    }
}

void shuffle_balls(int balls[]) {
    for (int i = 0; i < NUM_BALLS; i++) {
        int j = rand() % NUM_BALLS;
        int temp = balls[i];
        balls[i] = balls[j];
        balls[j] = temp;
    }
}

void generate_cards(card cards[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                cards[i].numbers[j][k] = 0;
                cards[i].marked[j][k] = 0;
            }
        }
    }

    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                int number = rand() % NUM_BALLS + 1;
                while (cards[i].numbers[j][k] != 0) {
                    number = rand() % NUM_BALLS + 1;
                }
                cards[i].numbers[j][k] = number;
            }
        }
    }
}

void print_cards(card cards[]) {
    for (int i = 0; i < NUM_CARDS; i++) {
        printf("Card %d:\n", i + 1);
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                printf("%d ", cards[i].numbers[j][k]);
            }
            printf("\n");
        }
        printf("\n");
    }
}

int check_for_winner(card cards[], int ball) {
    for (int i = 0; i < NUM_CARDS; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (cards[i].numbers[j][k] == ball) {
                    cards[i].marked[j][k] = 1;
                }
            }
        }

        int row_count = 0;
        int column_count = 0;
        int diagonal_count = 0;
        int reverse_diagonal_count = 0;

        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (cards[i].marked[j][k] == 1) {
                    row_count++;
                    column_count++;
                    if (j == k) {
                        diagonal_count++;
                    }
                    if (j + k == 4) {
                        reverse_diagonal_count++;
                    }
                }
            }
        }

        if (row_count == 5 || column_count == 5 || diagonal_count == 5 || reverse_diagonal_count == 5) {
            return i;
        }
    }

    return -1;
}

int main() {
    srand(time(NULL));

    int balls[NUM_BALLS];
    generate_balls(balls);
    shuffle_balls(balls);

    card cards[NUM_CARDS];
    generate_cards(cards);
    print_cards(cards);

    int winner = -1;
    int ball_index = 0;

    while (winner == -1) {
        int ball = balls[ball_index++];
        printf("Ball: %d\n", ball);

        winner = check_for_winner(cards, ball);
    }

    printf("Card %d wins!\n", winner + 1);

    return 0;
}