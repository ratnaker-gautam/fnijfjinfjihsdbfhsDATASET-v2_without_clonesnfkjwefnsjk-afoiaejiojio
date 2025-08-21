//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int roll;
    int player1Total = 0;
    int player2Total = 0;
    int roundTotal = 0;
    int rounds = 5;
    int i;

    printf("In fair Verona, where we lay our scene,\n");
    printf("Two star-crossed lovers take their chance with dice,\n");
    printf("Their fates entwined in every roll they make,\n");
    printf("Will fortune smile upon them, or prove fickle?\n\n");

    for (i = 1; i <= rounds; i++) {
        printf("Round %d:\n", i);
        player1Total = 0;
        player2Total = 0;

        while (player1Total + player2Total < 21) {
            printf("Player 1's turn (Romeo): ");
            roll = rand() % 6 + 1;
            player1Total += roll;
            printf("Romeo rolled a %d for a total of %d.\n", roll, player1Total);

            if (player1Total >= 21) {
                printf("Romeo has won this round!\n");
                break;
            }

            printf("Player 2's turn (Juliet): ");
            roll = rand() % 6 + 1;
            player2Total += roll;
            printf("Juliet rolled a %d for a total of %d.\n", roll, player2Total);

            if (player2Total >= 21) {
                printf("Juliet has won this round!\n");
                break;
            }
        }

        roundTotal += (player1Total > player2Total)? player1Total : player2Total;
    }

    printf("\nAfter %d rounds,\n", rounds);
    if (roundTotal > 105) {
        printf("Romeo and Juliet have proven their love true,\n");
        printf("Their dice have favored them with scores high.\n");
    } else if (roundTotal < 95) {
        printf("Alas, their luck was not enough to see,\n");
        printf("Their love endure beyond these games of chance.\n");
    } else {
        printf("Their fate remains uncertain, as it seems,\n");
        printf("Their love may yet prevail, or fall to chance's whims.\n");
    }

    return 0;
}