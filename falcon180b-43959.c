//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 75
#define MAX_CARDS 5

int main() {
    srand(time(NULL));
    int numbers[MAX_NUMBERS];
    int cards[MAX_CARDS][5];
    int i, j, k, l, m, n;
    int flag = 0;

    // Populate the numbers array
    for (i = 1; i <= MAX_NUMBERS; i++) {
        numbers[i - 1] = i;
    }

    // Shuffle the numbers array
    for (i = 0; i < MAX_NUMBERS; i++) {
        j = rand() % MAX_NUMBERS;
        int temp = numbers[i];
        numbers[i] = numbers[j];
        numbers[j] = temp;
    }

    // Populate the cards array
    for (i = 0; i < MAX_CARDS; i++) {
        for (j = 0; j < 5; j++) {
            do {
                k = rand() % MAX_NUMBERS;
            } while (k == i * 15 + j);
            cards[i][j] = numbers[k];
        }
    }

    // Print the cards
    for (i = 0; i < MAX_CARDS; i++) {
        for (j = 0; j < 5; j++) {
            printf("%3d ", cards[i][j]);
        }
        printf("\n");
    }

    // User input
    char input[10];
    while (1) {
        printf("Enter your numbers separated by spaces: ");
        scanf("%s", input);

        // Check if input is valid
        for (i = 0; i < strlen(input); i++) {
            if (input[i] < '1' || input[i] > '9') {
                printf("Invalid input.\n");
                break;
            }
        }

        if (i == strlen(input)) {
            // Convert input to numbers array
            int nums[strlen(input)];
            for (j = 0; j < strlen(input); j++) {
                nums[j] = input[j] - '0';
            }

            // Check for a win
            for (j = 0; j < MAX_CARDS; j++) {
                for (k = 0; k < 5; k++) {
                    for (l = 0; l < strlen(input); l++) {
                        if (cards[j][k] == nums[l]) {
                            flag = 1;
                            break;
                        }
                    }
                    if (flag) {
                        break;
                    }
                }
                if (flag) {
                    break;
                }
            }

            if (flag) {
                printf("Congratulations! You won!\n");
                break;
            } else {
                printf("Sorry, you didn't win this time.\n");
            }
        }
    }

    return 0;
}