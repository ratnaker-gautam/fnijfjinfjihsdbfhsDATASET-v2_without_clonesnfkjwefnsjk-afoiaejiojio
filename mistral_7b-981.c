//MISTRAL-7B DATASET v1.0 Category: Table Game ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TABLE_SIZE 10
#define MIN_BET 1
#define MAX_BET 100

int main() {
    int table[TABLE_SIZE] = {0};
    int roll_number, bet_number, bet_amount, sum = 0;
    int i, j;

    srand(time(NULL));

    printf("Welcome to the Table Game!\n");
    printf("----------------------------\n");

    while (1) {
        printf("\nCurrent bets:\n");
        for (i = 0; i < TABLE_SIZE; i++) {
            if (table[i] > 0) {
                printf("%d: %d\n", i, table[i]);
                sum += table[i];
            }
        }

        printf("\nYour current balance: %d\n", sum);

        printf("\nRoll the dice (0-9) or type 'q' to quit: ");
        scanf("%d", &roll_number);

        if (roll_number == 'q') {
            printf("Thanks for playing!\n");
            return 0;
        }

        printf("Rolled number: %d\n", roll_number);

        printf("\nPlace your bets (min %d, max %d):\n", MIN_BET, MAX_BET);
        for (i = 0; i < TABLE_SIZE; i++) {
            printf("\n%d: ", i);
            scanf("%d", &bet_number);

            if (bet_number < 0 || bet_number > 9 || bet_number == roll_number) {
                printf("Invalid bet, please try again.\n");
                i--;
                continue;
            }

            printf("Place how much you want to bet: ");
            scanf("%d", &bet_amount);

            if (bet_amount < MIN_BET || bet_amount > sum) {
                printf("Invalid bet amount, please try again.\n");
                i--;
                continue;
            }

            table[i] += bet_amount;
            sum -= bet_amount;
        }

        for (i = 0; i < TABLE_SIZE; i++) {
            if (table[i] > 0) {
                for (j = 0; j < TABLE_SIZE; j++) {
                    if (table[j] > 0 && table[i] == table[j]) {
                        printf("\nYou have a tie between %d and %d!\n", i, j);
                        table[i] -= bet_amount;
                        table[j] -= bet_amount;
                        sum += bet_amount * 2;
                        break;
                    }
                }
            }
        }

        printf("\nYour current balance: %d\n", sum);
    }

    return 0;
}