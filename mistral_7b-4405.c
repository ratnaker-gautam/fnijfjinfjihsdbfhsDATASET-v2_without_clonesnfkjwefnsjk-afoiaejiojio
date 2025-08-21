//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PLAYERS 4
#define NUM_DICE 5

typedef struct player {
    int number;
    int score;
} Player;

void roll_dice(int dice[], int num_dice) {
    int i;
    for (i = 0; i < num_dice; i++) {
        dice[i] = rand() % 6 + 1;
    }
}

void print_dice(int dice[], int num_dice) {
    int i;
    printf("Player %d's turn:\n", getpid());
    for (i = 0; i < num_dice; i++) {
        printf("Dice %d: %d\n", i + 1, dice[i]);
    }
}

void calculate_score(int dice[], int num_dice, int *score) {
    int i, sum = 0;
    for (i = 0; i < num_dice; i++) {
        sum += dice[i];
    }
    *score = sum;
}

int main() {
    int pid = getpid();
    Player players[NUM_PLAYERS];
    int i, dice[NUM_DICE];

    srand(time(NULL));

    for (i = 0; i < NUM_PLAYERS; i++) {
        players[i].number = i + 1;
        players[i].score = 0;
    }

    while (1) {
        for (i = 0; i < NUM_PLAYERS; i++) {
            roll_dice(dice, NUM_DICE);
            print_dice(dice, NUM_DICE);
            calculate_score(dice, NUM_DICE, &players[i].score);
            printf("Player %d scored %d points.\n", players[i].number, players[i].score);

            if (players[i].score >= 60) {
                printf("Player %d wins!\n", players[i].number);
                break;
            }
        }
    }

    return 0;
}