//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARDS 25
#define MAX_BINGO 5

int main() {
    srand(time(NULL));

    int card[MAX_CARDS];
    int bingo[MAX_BINGO][MAX_BINGO];

    for (int i = 0; i < MAX_CARDS; i++) {
        card[i] = rand() % 90 + 1;
    }

    for (int i = 0; i < MAX_BINGO; i++) {
        for (int j = 0; j < MAX_BINGO; j++) {
            bingo[i][j] = rand() % 90 + 1;
        }
    }

    int player_card = 0;
    int bingo_card = 0;

    while (player_card < 5 && bingo_card < 5) {
        int num = rand() % 90 + 1;

        if (num == card[player_card]) {
            player_card++;
        }

        for (int i = 0; i < MAX_BINGO; i++) {
            for (int j = 0; j < MAX_BINGO; j++) {
                if (num == bingo[i][j]) {
                    bingo_card++;
                }
            }
        }
    }

    if (player_card == 5) {
        printf("Player wins!\n");
    } else {
        printf("Bingo wins!\n");
    }

    return 0;
}