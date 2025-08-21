//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TERMS 1000

int main() {
    int n, i, j, fib[MAX_TERMS];
    char repeat;
    float avg_time;
    
    printf("Welcome to the Fibonacci Sequence Visualizer!\n");
    printf("This program will generate a visual representation of the Fibonacci sequence up to %d terms.\n", MAX_TERMS);
    printf("Press any key to begin...\n");
    
    fflush(stdin);
    getchar();
    
    srand(time(NULL)); // Seed the random number generator with the current time
    
    // Initialize the Fibonacci sequence
    fib[0] = 0;
    fib[1] = 1;
    
    // Generate the remaining terms
    for (i = 2; i < MAX_TERMS; i++) {
        fib[i] = rand() % 1000; // Generate a random number between 0 and 999
    }
    
    // Print the sequence
    printf("\nFibonacci Sequence:\n");
    for (i = 0; i < MAX_TERMS; i++) {
        printf("%d ", fib[i]);
    }
    printf("\n\n");
    
    // Visualize the sequence
    system("clear"); // Clear the console screen
    
    printf("Visualizing the Fibonacci sequence...\n");
    for (i = 0; i < MAX_TERMS; i++) {
        for (j = 0; j < fib[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
    
    // Calculate the average time taken to generate the sequence
    avg_time = (float)clock() / CLOCKS_PER_SEC;
    printf("\nAverage time taken to generate the sequence: %.2f seconds\n", avg_time);
    
    // Ask the user if they want to repeat the process
    printf("Do you want to repeat the process? (y/n): ");
    scanf(" %c", &repeat);
    
    if (repeat == 'y' || repeat == 'Y') {
        main(); // Recursive call to main function
    }
    
    return 0;
}