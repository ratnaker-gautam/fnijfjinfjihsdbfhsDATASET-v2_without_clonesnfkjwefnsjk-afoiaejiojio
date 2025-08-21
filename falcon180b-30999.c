//Falcon-180B DATASET v1.0 Category: Sorting ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10
#define NUM_PLAYERS 2

int main(int argc, char **argv) {
    srand(time(NULL));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Unsorted array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int playerScores[NUM_PLAYERS] = {0, 0};
    int currentPlayer = 0;

    while (1) {
        system("clear");
        printf("Player 1 score: %d\n", playerScores[0]);
        printf("Player 2 score: %d\n", playerScores[1]);
        printf("Press enter to sort\n");
        getchar();

        int tempArr[SIZE];
        for (int i = 0; i < SIZE; i++) {
            tempArr[i] = arr[i];
        }

        int sorted = 0;
        while (!sorted) {
            system("clear");
            printf("Player %d's turn to sort:\n", currentPlayer + 1);
            for (int i = 0; i < SIZE; i++) {
                printf("%d ", tempArr[i]);
            }
            printf("\n");

            int choice;
            scanf("%d", &choice);

            if (choice >= 0 && choice < SIZE) {
                for (int j = choice; j > 0; j--) {
                    int temp = tempArr[j];
                    tempArr[j] = tempArr[j - 1];
                    tempArr[j - 1] = temp;
                }
            }

            sorted = 1;
            for (int i = 1; i < SIZE; i++) {
                if (tempArr[i - 1] > tempArr[i]) {
                    sorted = 0;
                    break;
                }
            }
        }

        for (int i = 0; i < SIZE; i++) {
            arr[i] = tempArr[i];
        }

        currentPlayer = (currentPlayer + 1) % NUM_PLAYERS;
        playerScores[currentPlayer]++;
    }

    return 0;
}