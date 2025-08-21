//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_FIB 12

void print_fibonacci(int n) {
    long long fib[MAX_FIB];
    fib[0] = 0; // Fibonacci initialization
    fib[1] = 1;

    for (int i = 2; i < n; i++) {
        fib[i] = fib[i - 1] + fib[i - 2];
    }

    printf("\nFibonacci Sequence Visualizer\n");
    printf("================================\n\n");
    
    for (int i = 0; i < n; i++) {
        // Print Fibonacci value
        printf("%lld\t", fib[i]);
        
        // Print visual representation
        for (long long j = 0; j < fib[i]; j += 100000) { // Adjust scale
            printf("#");
            fflush(stdout);  // Ensure the output is shown immediately
            usleep(100);     // Slow down for visual effect
        }
        printf("\n");
        
        sleep(1); // Adding a pause for better visualization
    }
}

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear screen
}

int main() {
    clear_screen();

    printf("Welcome to the Retro Fibonacci Visualizer!\n");
    printf("Generating the Fibonacci sequence...\n");

    print_fibonacci(MAX_FIB);

    printf("\nPress Enter to exit.\n");
    getchar(); // Wait for user input before exiting

    return 0;
}