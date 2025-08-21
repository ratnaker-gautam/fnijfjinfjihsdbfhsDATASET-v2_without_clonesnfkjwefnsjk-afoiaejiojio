//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_TERMS 100
#define MAX_NUM_CHARS 11

int main(int argc, char *argv[]) {
    int num_terms = 0;
    int num_chars = 0;
    char input_buffer[MAX_NUM_CHARS];

    printf("Enter the number of terms to generate: ");
    while (fgets(input_buffer, MAX_NUM_CHARS, stdin)!= NULL) {
        num_chars = strlen(input_buffer);
        if (num_chars > 0 && input_buffer[num_chars - 1] == '\n') {
            input_buffer[--num_chars] = '\0';
        }
        num_terms = atoi(input_buffer);
        if (num_terms <= 0 || num_terms > MAX_TERMS) {
            printf("Invalid input. Please enter a number between 1 and %d: ", MAX_TERMS);
        }
    }

    int *fibonacci_numbers = (int *)malloc(num_terms * sizeof(int));
    if (fibonacci_numbers == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    fibonacci_numbers[0] = 0;
    fibonacci_numbers[1] = 1;

    for (int i = 2; i < num_terms; i++) {
        fibonacci_numbers[i] = fibonacci_numbers[i - 1] + fibonacci_numbers[i - 2];
    }

    printf("Fibonacci sequence up to %d terms:\n", num_terms);

    for (int i = 0; i < num_terms; i++) {
        int num_digits = (int)log10(fibonacci_numbers[i]) + 1;
        char output_buffer[MAX_NUM_CHARS];
        sprintf(output_buffer, "%d (%d digits)\n", fibonacci_numbers[i], num_digits);
        printf(output_buffer);
    }

    free(fibonacci_numbers);

    return 0;
}