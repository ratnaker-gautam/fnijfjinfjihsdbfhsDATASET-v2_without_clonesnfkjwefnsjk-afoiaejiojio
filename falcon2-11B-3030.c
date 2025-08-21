//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int grid[8][8];
    int aliens[8][3];
    int player[3];
    int score = 0;
    int alien_count = 0;

    srand(time(0));

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            grid[i][j] = rand() % 2;
        }
    }

    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 3; j++) {
            aliens[i][j] = rand() % 2;
        }
    }

    player[0] = rand() % 7;
    player[1] = rand() % 7;
    player[2] = rand() % 2;

    printf("Alien Grid:\n");
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            printf("%d", grid[i][j]);
            if (j % 3 == 2) {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("Player Position:\n");
    printf("X: %d\n", player[0]);
    printf("Y: %d\n", player[1]);
    printf("Direction: %d\n", player[2]);

    while (score < 5) {
        printf("Score: %d\n", score);
        printf("Alien Grid:\n");
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                printf("%d", grid[i][j]);
                if (j % 3 == 2) {
                    printf(" ");
                }
            }
            printf("\n");
        }

        printf("Player Position:\n");
        printf("X: %d\n", player[0]);
        printf("Y: %d\n", player[1]);
        printf("Direction: %d\n", player[2]);

        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (grid[i][j] == 1) {
                    for (int k = 0; k < 3; k++) {
                        if (aliens[i][k] == 1) {
                            score++;
                            grid[i][j] = 0;
                            aliens[i][k] = 0;
                        }
                    }
                }
            }
        }

        if (score >= 5) {
            break;
        }

        printf("Player Move:\n");
        if (player[2] == 0) {
            player[0] = (player[0] + 1) % 8;
        } else if (player[2] == 1) {
            player[1] = (player[1] + 1) % 8;
        } else {
            player[2] = (player[2] + 1) % 2;
        }
    }

    printf("Game Over! Your score is %d.\n", score);
    return 0;
}