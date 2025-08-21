//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i, j, num, count = 0;
    int bingo[5][5] = { {1, 2, 3, 4, 5},
                        {6, 7, 8, 9, 10},
                        {11, 12, 13, 14, 15},
                        {16, 17, 18, 19, 20},
                        {21, 22, 23, 24, 25} };
    char choice;

    srand(time(NULL));

    do {
        system("clear");
        printf("Welcome to Bingo Simulator!\n\n");
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 5; j++) {
                printf("%d ", bingo[i][j]);
            }
            printf("\n");
        }
        printf("\nDo you want to play again? (y/n): ");
        scanf("%c", &choice);
        if (choice == 'y' || choice == 'Y') {
            count++;
            system("clear");
            printf("Round %d:\n\n", count);
            for (i = 0; i < 5; i++) {
                for (j = 0; j < 5; j++) {
                    num = rand() % 25 + 1;
                    while (num == 0) {
                        num = rand() % 25 + 1;
                    }
                    bingo[i][j] = num;
                    printf("%d ", bingo[i][j]);
                }
                printf("\n");
            }
            if (count == 1) {
                printf("\nYou won the game!");
            } else {
                printf("\nDo you want to play again? (y/n): ");
                scanf("%c", &choice);
            }
        }
    } while (choice == 'y' || choice == 'Y');

    return 0;
}