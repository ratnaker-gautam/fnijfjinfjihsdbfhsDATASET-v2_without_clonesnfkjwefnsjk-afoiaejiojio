//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000

int main() {
    int i, j, k, n;
    double a[SIZE], b[SIZE], c[SIZE], sum, avg;
    char op;

    srand(time(NULL)); // seed the random number generator

    for (i = 0; i < SIZE; i++) {
        a[i] = rand() % 100; // generate random numbers for the first array
        b[i] = rand() % 100; // generate random numbers for the second array
    }

    printf("Enter the operation (+, -, *, /): ");
    scanf("%c", &op); // get the operation from the user

    switch (op) {
        case '+':
            for (i = 0; i < SIZE; i++) {
                c[i] = a[i] + b[i]; // perform addition of the two arrays
            }
            break;
        case '-':
            for (i = 0; i < SIZE; i++) {
                c[i] = a[i] - b[i]; // perform subtraction of the two arrays
            }
            break;
        case '*':
            for (i = 0; i < SIZE; i++) {
                c[i] = a[i] * b[i]; // perform multiplication of the two arrays
            }
            break;
        case '/':
            for (i = 0; i < SIZE; i++) {
                if (b[i] == 0) {
                    printf("Error: Division by zero is not allowed.\n");
                    exit(1);
                }
                c[i] = a[i] / b[i]; // perform division of the two arrays
            }
            break;
        default:
            printf("Error: Invalid operation.\n");
            exit(1);
    }

    printf("The result of the operation is:\n");
    for (i = 0; i < SIZE; i++) {
        printf("%d ", c[i]); // print the result of the operation
    }
    printf("\n");

    avg = 0;
    for (i = 0; i < SIZE; i++) {
        avg += c[i]; // calculate the average of the result
    }
    avg /= SIZE;

    printf("The average of the result is: %.2f\n", avg); // print the average of the result

    return 0;
}