//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 100
#define MIN 1
#define MAX 100

int main() {
    int periodic_table[SIZE];
    int i, j, k, n, m, count = 0;
    int element, position;
    char again;

    srand(time(NULL));

    for (i = 0; i < SIZE; i++) {
        periodic_table[i] = rand() % (MAX - MIN + 1) + MIN;
    }

    do {
        printf("Periodic Table Quiz\n");
        printf("--------------------\n");

        printf("Enter the number of elements you want to guess: ");
        scanf("%d", &n);

        for (i = 0; i < n; i++) {
            m = rand() % SIZE;
            element = periodic_table[m];
            position = rand() % SIZE;

            printf("Guess the element at position %d:\n", position + 1);

            for (j = 0; j < SIZE; j++) {
                if (j == position) {
                    printf("%d. ", element);
                } else {
                    printf("%d. ", periodic_table[j]);
                }
            }

            printf("\nEnter your guess: ");
            scanf("%d", &k);

            if (k == element) {
                printf("Correct!\n");
                count++;
            } else {
                printf("Incorrect. The correct answer is %d.\n", element);
            }
        }

        printf("You got %d out of %d correct.\n", count, n);
        printf("Play again? (y/n): ");
        scanf(" %c", &again);

    } while (again == 'y' || again == 'Y');

    return 0;
}