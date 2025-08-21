//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TERMS 1000

void generate_fibonacci_sequence(int num_terms) {
    int fibonacci_sequence[MAX_TERMS];
    int i, j, k;

    fibonacci_sequence[0] = 0;
    fibonacci_sequence[1] = 1;

    for (i = 2; i < num_terms; i++) {
        fibonacci_sequence[i] = fibonacci_sequence[i-1] + fibonacci_sequence[i-2];
    }

    printf("The Fibonacci sequence with %d terms:\n", num_terms);

    for (i = 0; i < num_terms; i++) {
        printf("%d ", fibonacci_sequence[i]);
    }

    printf("\n");
}

void visualize_fibonacci_sequence(int num_terms) {
    int i, j;
    char *fibonacci_string;
    int fibonacci_sequence[MAX_TERMS];
    int fibonacci_index = 0;

    generate_fibonacci_sequence(num_terms);

    fibonacci_string = (char *)malloc(num_terms * 2 + 1);

    for (i = 0; i < num_terms; i++) {
        sprintf(fibonacci_string + i * 2, "%d ", fibonacci_sequence[i]);
    }

    for (i = 0; i < num_terms; i++) {
        for (j = 0; j < fibonacci_sequence[i]; j++) {
            printf("*");
        }
        printf("\n");
    }

    printf("The Fibonacci sequence with %d terms:\n", num_terms);

    for (i = 0; i < num_terms; i++) {
        printf("%s ", fibonacci_string + i * 2);
    }

    printf("\n");

    free(fibonacci_string);
}

int main() {
    int num_terms;
    srand(time(NULL));
    num_terms = rand() % MAX_TERMS + 1;

    printf("Generating a Fibonacci sequence with %d terms:\n", num_terms);
    visualize_fibonacci_sequence(num_terms);

    return 0;
}