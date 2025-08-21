//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10000

int main() {

    int arr[SIZE];
    int i, j, n, target, found = 0;
    clock_t start, end;
    double cpu_time_used;

    printf("Welcome to the Amazing World of C Searching Algorithms!\n");
    printf("I'm your host, the one and only... ALGORITHM MAN!\n");
    printf("Today, we're going to explore the exciting world of linear search!\n");

    srand(time(0));

    // Populate array with random numbers
    for (i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("\nHere's our lovely array:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n\nNow, let's find a number in this array using linear search!\n");
    scanf("%d", &target);

    start = clock();

    for (i = 0; i < SIZE; i++) {
        if (arr[i] == target) {
            found = 1;
            break;
        }
    }

    end = clock();
    cpu_time_used = ((double) (end - start)) / CLOCKS_PER_SEC;

    if (found == 1) {
        printf("\nWe found your number at position %d in %.6f seconds!\n", i+1, cpu_time_used);
    } else {
        printf("\nSorry, we couldn't find your number in this array.\n");
    }

    return 0;
}