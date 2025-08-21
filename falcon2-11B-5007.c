//Falcon2-11B DATASET v1.0 Category: Bingo Simulator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int nPlayers = 100;
    int nCards = 25;
    int nBalls = 75;
    int nBingo = 0;

    char players[nPlayers][100];
    char cards[nCards][5][5];

    srand(time(NULL));

    for (int i = 0; i < nPlayers; i++) {
        strcpy(players[i], "Player ");
        players[i][strlen("Player ")] = '\0';
    }

    for (int i = 0; i < nCards; i++) {
        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                int ball = rand() % 75;
                cards[i][j][k] = ball;
            }
        }
    }

    for (int i = 0; i < nBalls; i++) {
        int ball = rand() % 75;
        int column = ball / 5;
        int row = ball % 5;

        printf("%s: %d | %d\n", players[i], cards[i][column][row], i + 1);
    }

    for (int i = 0; i < nCards; i++) {
        int column = -1;
        int row = -1;
        int sum = 0;

        for (int j = 0; j < 5; j++) {
            for (int k = 0; k < 5; k++) {
                if (cards[i][j][k] == nBalls) {
                    column = j;
                    row = k;
                } else {
                    sum += cards[i][j][k];
                }
            }
        }

        if (sum == 0) {
            nBingo++;
            printf("BINGO! %s\n", players[i]);
        }
    }

    printf("Total number of Bingos: %d\n", nBingo);

    return 0;
}