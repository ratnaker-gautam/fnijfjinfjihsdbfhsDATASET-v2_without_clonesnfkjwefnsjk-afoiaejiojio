//Falcon-180B DATASET v1.0 Category: Error handling ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_ERRORS 10

int main(void) {
    int errors = 0;
    int i;
    double x, y;
    char input[100];
    clock_t start_time, end_time;

    printf("Welcome to the Alan Turing Error Handling Program!\n");
    printf("This program will perform mathematical operations and handle errors.\n");
    printf("Enter 'exit' to end the program.\n");

    while (1) {
        printf("Enter an operation (e.g. '5 + 7'): ");
        fgets(input, 100, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        x = atof(input);

        if (errors >= MAX_ERRORS) {
            printf("Error: Too many errors. Exiting program.\n");
            exit(1);
        }

        switch (rand() % 4) {
            case 0:
                y = sqrt(x);
                break;
            case 1:
                y = pow(x, 2);
                break;
            case 2:
                y = log(x);
                break;
            case 3:
                y = sin(x);
                break;
            default:
                printf("Error: Invalid operation.\n");
                errors++;
                continue;
        }

        end_time = clock();
        printf("Result: %.2f\n", y);
        printf("Time taken: %.6fs\n", (double)(end_time - start_time) / CLOCKS_PER_SEC);

        start_time = clock();
    }

    return 0;
}