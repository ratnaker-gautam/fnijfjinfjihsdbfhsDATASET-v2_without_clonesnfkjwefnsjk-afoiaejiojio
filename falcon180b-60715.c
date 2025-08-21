//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));

    int num_players = rand() % 5 + 2;
    int player_cards[num_players][5][5];
    int called_numbers[100];

    int i, j, k, l, m, n, o;

    for (i = 0; i < num_players; i++) {
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 5; k++) {
                player_cards[i][j][k] = rand() % 16 + 1;
            }
        }
    }

    int num_called = 0;

    printf("Welcome to Bingo!\n");
    printf("There are %d players.\n", num_players);

    while (num_called < 75) {
        int num = rand() % 16 + 1;
        if (num == 0) {
            printf("BINGO!\n");
            break;
        }
        if (num_called >= 5) {
            printf("\n");
        }
        printf("%d ", num);
        num_called++;
    }

    for (i = 0; i < num_players; i++) {
        for (j = 0; j < 5; j++) {
            for (k = 0; k < 5; k++) {
                printf("%d ", player_cards[i][j][k]);
            }
            printf("\n");
        }
    }

    return 0;
}