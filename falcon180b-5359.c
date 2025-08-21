//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: romantic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define SIZE 5
#define NUM_BALLS 75

int main() {
    int bingo_card[SIZE][SIZE] = { {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 0, 0, 0, 0} };
    int num_called = 0;
    int player_won = 0;
    int i, j, k, l;
    int num;
    int called_numbers[NUM_BALLS];
    char input[10];
    srand(time(NULL));

    printf("Welcome to the Bingo game!\n\n");

    // Fill the bingo card with random numbers
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            bingo_card[i][j] = rand() % 16;
        }
    }

    // Display the bingo card
    printf("Your bingo card:\n");
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            printf("%d ", bingo_card[i][j]);
        }
        printf("\n");
    }

    // Call the bingo numbers
    for (k = 0; k < NUM_BALLS - 1; k++) {
        do {
            num = rand() % 16;
        } while (num == 0);
        called_numbers[k] = num;
        printf("Bingo number %d is %d\n", k + 1, num);
        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {
                if (bingo_card[i][j] == num) {
                    bingo_card[i][j] = 0;
                    num_called++;
                }
            }
        }
        if (num_called == 5) {
            player_won = 1;
            break;
        }
    }

    // Check if the player has won
    if (player_won) {
        printf("\nCongratulations, you have won the game!\n");
    } else {
        printf("\nSorry, you did not win this time.\n");
    }

    // Ask the player if they want to play again
    printf("\nDo you want to play again? (y/n): ");
    scanf("%s", input);
    if (input[0] == 'y' || input[0] == 'Y') {
        main();
    } else {
        printf("\nThank you for playing!\n");
        return 0;
    }
}