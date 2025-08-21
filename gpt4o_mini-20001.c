//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_TERMS 20

void generate_fibonacci(int *fibonacci, int terms) {
    fibonacci[0] = 0;
    fibonacci[1] = 1;
    for (int i = 2; i < terms; i++) {
        fibonacci[i] = fibonacci[i - 1] + fibonacci[i - 2];
    }
}

void visualize_fibonacci(int *fibonacci, int terms) {
    printf("Fibonacci Sequence Visualization:\n");
    for (int i = 0; i < terms; i++) {
        int number = fibonacci[i];
        printf("%d: ", number);
        for (int j = 0; j < number; j++) {
            printf("*");
        }
        printf("\n");
        usleep(500000); // Pause for half a second to visualize
    }
}

void print_intro() {
    printf("Welcome to the Fibonacci Sequence Visualizer!\n");
    printf("This program generates and visualizes the first %d terms of the Fibonacci sequence.\n\n", MAX_TERMS);
}

void print_exit_message() {
    printf("\nThank you for using the Fibonacci Sequence Visualizer!\n");
    printf("Press Enter to exit...");
    getchar();
}

int main() {
    int fibonacci[MAX_TERMS] = {0};
    int terms = MAX_TERMS;

    print_intro();

    generate_fibonacci(fibonacci, terms);
    
    visualize_fibonacci(fibonacci, terms);
    
    print_exit_message();

    return 0;
}