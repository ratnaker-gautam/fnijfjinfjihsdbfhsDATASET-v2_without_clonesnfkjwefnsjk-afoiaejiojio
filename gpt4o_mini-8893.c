//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: Cyberpunk
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 25

// Function to clear the terminal
void clear() {
    printf("\033[H\033[J");
}

// Function to generate a random character for the cyberpunk theme
char random_char() {
    const char *chars = "0123456789ABCDEF";
    return chars[rand() % 16];
}

// Function to print a cyberpunk style pattern
void print_cyber_pattern() {
    for (int row = 0; row < HEIGHT; row++) {
        for (int col = 0; col < WIDTH; col++) {
            if ((row + col) % 2 == 0) {
                printf("%c", random_char());
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

// Function to change text color based on the cyberpunk aesthetics
void set_color(const char *color) {
    if (strcmp(color, "red") == 0) {
        printf("\033[31m");
    } else if (strcmp(color, "green") == 0) {
        printf("\033[32m");
    } else if (strcmp(color, "blue") == 0) {
        printf("\033[34m");
    } else if (strcmp(color, "cyan") == 0) {
        printf("\033[36m");
    } else if (strcmp(color, "magenta") == 0) {
        printf("\033[35m");
    } else {
        printf("\033[0m");
    }
}

// Main function to run the cyberpunk pattern display
int main() {
    // Seed random number generator
    srand(time(NULL));
    
    // Set terminal settings
    set_color("cyan");
    
    // Infinite loop to continuously display patterns
    while (1) {
        clear();
        
        // Print pattern
        print_cyber_pattern();
        
        // Reset to default color after displaying
        set_color("reset");
        
        // Delay for better visualization
        usleep(200000); // Sleep for 200 milliseconds
    }
    
    return 0;
}