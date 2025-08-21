//GPT-4o-mini DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <termios.h>
#include <fcntl.h>

#define MAX_FIBO 25
#define WIDTH 80
#define HEIGHT 25
#define DELAY 300000

// Function to set the terminal to raw mode
void set_raw_mode() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &raw);
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

// Function to reset terminal settings
void reset_terminal_mode() {
    struct termios raw;
    tcgetattr(STDIN_FILENO, &raw);
    raw.c_lflag |= (ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
}

// Function to check for key input without blocking
int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

// Function to calculate Fibonacci numbers
void generate_fibonacci(int fib[], int n) {
    fib[0] = 0;
    fib[1] = 1;
    for (int i = 2; i < n; i++) {
        fib[i] = fib[i-1] + fib[i-2];
    }
}

// Function to display Fibonacci numbers in a Cyberpunk style
void display_fibonacci(int fib[], int count) {
    printf("\033[1;36m"); // Cyberpunk blue color
    for (int i = 0; i < count; i++) {
        int spaces = WIDTH / (count + 1);
        if (i > 0) {
            printf(" ");
        }
        printf("\033[1;%dm%d\033[0m", 31 + (i % 7), fib[i]); // Assign colors
        for (int j = 0; j < spaces; j++) {
            printf(" ");
        }
    }
    printf("\n\n");
}

int main() {
    int fib[MAX_FIBO];
    
    // Set terminal to raw mode for better interaction
    set_raw_mode();
    
    // Generate Fibonacci numbers
    generate_fibonacci(fib, MAX_FIBO);
    
    int count = MAX_FIBO;
    while (1) {
        // Clear the screen
        printf("\033[H\033[J");
        
        // Display the Fibonacci sequence
        display_fibonacci(fib, count);
        
        // Show instructions
        printf("\033[1;37mPress 'q' to quit.\033[0m\n");
        
        // Induce a delay for visualization
        usleep(DELAY);
        
        // Check for key press
        if (kbhit()) {
            char c = getchar();
            if (c == 'q') {
                break; // Quit the program
            }
        }
    }
    
    // Reset terminal settings
    reset_terminal_mode();
    
    return 0;
}