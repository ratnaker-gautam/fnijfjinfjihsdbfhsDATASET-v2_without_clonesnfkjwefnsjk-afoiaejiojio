//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

struct bingo_card {
    int card[5][5];
    int num_balls;
};

void generate_bingo_card(struct bingo_card* card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            card->card[i][j] = rand() % 25 + 1;
        }
    }
    card->num_balls = 0;
}

int check_bingo(struct bingo_card* card) {
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (card->card[i][j] == 0) {
                return 0;
            }
        }
    }
    return 1;
}

int simulate_bingo_game(struct bingo_card* card) {
    int num_balls = 0;
    while (!check_bingo(card)) {
        num_balls++;
        srand(time(NULL));
        int ball = rand() % 25 + 1;
        printf("Drawing ball %d: %d\n", num_balls, ball);
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                if (card->card[i][j] == ball) {
                    card->card[i][j] = 0;
                    if (++num_balls == 25) {
                        printf("Congratulations! You have a bingo!\n");
                        return 1;
                    }
                }
            }
        }
    }
    printf("Sorry, you did not get a bingo.\n");
    return 0;
}

void handle_user_input(struct bingo_card* card) {
    printf("Welcome to the C Bingo Simulator!\n");
    printf("Please enter your card:\n");
    printf("1. ");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            scanf("%d", &card->card[i][j]);
        }
    }
    printf("2. ");
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            printf("%d ", card->card[i][j]);
        }
    }
    printf("\n");
}

int main() {
    struct bingo_card card;
    generate_bingo_card(&card);
    simulate_bingo_game(&card);
    handle_user_input(&card);
    return 0;
}