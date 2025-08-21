//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define N 10

int main() {
    int arr[N];
    int i, j, k, sum = 0;
    char str[N][50];

    // Generate a random number array
    for (i = 0; i < N; i++) {
        arr[i] = rand() % 100;
    }

    // Print the array
    for (i = 0; i < N; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Calculate the sum of the array
    for (i = 0; i < N; i++) {
        sum += arr[i];
    }

    // Print the sum
    printf("Sum: %d\n", sum);

    // Generate a random string
    for (i = 0; i < N; i++) {
        str[i][0] = 'a' + (rand() % 26);
        str[i][1] = 0;
    }

    // Print the string
    for (i = 0; i < N; i++) {
        printf("%s ", str[i]);
    }
    printf("\n");

    // Calculate the sum of the string characters
    for (i = 0; i < N; i++) {
        for (j = 0; j < strlen(str[i]); j++) {
            sum += (int)str[i][j] - 'a' + 1;
        }
    }

    // Print the sum of the string characters
    printf("Sum of string characters: %d\n", sum);

    // Generate a random integer
    int x = rand() % 100;

    // Check if x is a prime number
    for (i = 2; i < x; i++) {
        if (x % i == 0) {
            printf("X is not prime\n");
            break;
        }
    }
    if (x == i) {
        printf("X is prime\n");
    }

    return 0;
}