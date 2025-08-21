//MISTRAL-7B DATASET v1.0 Category: Memory Game ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 8

int main() {
    int cards[N][N];
    int i, j, pos1, pos2, guess1, guess2;
    int flag = 1;

    srand(time(NULL));

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            cards[i][j] = rand() % 2;
        }
    }

    printf("------------------------\n");
    printf(" MEMORY GAME \n");
    printf("------------------------\n");

    do {
        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                cards[i][j] ^= (i + j) & 1;
            }
        }

        for (i = 0; i < N; i++) {
            for (j = 0; j < N; j++) {
                printf("%d ", cards[i][j]);
            }
            printf("\n");
        }

        printf("\n");

        do {
            do {
                pos1 = rand() % N;
                pos2 = rand() % N;
            } while (cards[pos1][pos2] == cards[pos2][pos1]);

            cards[pos1][pos2] = cards[pos2][pos1] = 1;
            printf("Card %d %d is matched. \n", pos1 + 1, pos2 + 1);

        } while ((N * N) > 2);

        printf("\nCongratulations! You have matched all the cards.\n");

        do {
            printf("\nDo you want to play again? (Y/N): ");
            scanf("%c", &guess1);
        } while (guess1 != 'Y' && guess1 != 'N');

    } while (guess1 == 'Y');

    return 0;
}