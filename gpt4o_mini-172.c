//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

// Function to configure terminal for input
void configureTerminal() {
    struct termios new_termios;
    tcgetattr(STDIN_FILENO, &new_termios);
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);
}

// Function to reset terminal settings
void resetTerminal(struct termios* original_termios) {
    tcsetattr(STDIN_FILENO, TCSANOW, original_termios);
}

// Function to check if keyboard input is available
int kbhit(void) {
    struct timeval tv;
    fd_set readfds;

    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    return select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);
}

// Function to generate Fibonacci sequence and display as a visualizer
void fibonacciVisualizer(int count) {
    long long int a = 0, b = 1, c;
    printf("Fibonacci Sequence Visualization:\n\n");
    
    for (int i = 0; i < count; ++i) {
        // Calculate next Fibonacci number
        printf("%lld ", a);
        c = a + b;
        a = b;
        b = c;

        // Simple visual representation
        for (int j = 0; j < a; ++j) {
            printf("*");
        }
        printf("\n");
        fflush(stdout); // Force stdout to flush
        usleep(500000); // Sleep for 0.5 seconds for better visibility
    }
}

int main() {
    int count;
    struct termios original_termios;

    // Store the original terminal settings
    tcgetattr(STDIN_FILENO, &original_termios);

    // Configure terminal for non-canonical mode
    configureTerminal();

    printf("Enter the number of Fibonacci sequence elements to visualize: ");
    
    // Input validation for integer count
    while (1) {
        if (scanf("%d", &count) != 1 || count <= 0) {
            while (getchar() != '\n'); // Clear input buffer
            printf("Please enter a positive integer: ");
        } else {
            break;
        }
    }

    // Start displaying the Fibonacci sequence
    fibonacciVisualizer(count);

    // Prompt user to quit
    printf("\nPress any key to exit...");
    
    // Wait for user input before exiting
    while (!kbhit());

    // Reset terminal settings
    resetTerminal(&original_termios);

    return 0;
}