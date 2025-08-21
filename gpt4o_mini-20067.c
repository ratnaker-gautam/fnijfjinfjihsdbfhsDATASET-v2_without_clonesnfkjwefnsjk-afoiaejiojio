//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: retro
#include <stdio.h>
#include <unistd.h>

#define MAX_LEVELS 10
#define DELAY 200000 // Delay in microseconds

void print_spaces(int n) {
    for (int i = 0; i < n; i++) {
        printf(" ");
    }
}

void print_pattern(int level) {
    int spaces = MAX_LEVELS - level;
    
    print_spaces(spaces);
    for (int i = 0; i < level * 2 - 1; i++) {
        printf("*");
    }
    printf("\n");
}

void clear_screen() {
    // ANSI escape code to clear the screen
    printf("\033[H\033[J");
}

int main() {
    printf("====== Retro Pattern Printing ======\n");
    printf("      By Your Favorite Programmer\n");
    printf("===================================\n");
    
    // An endless loop to create a retro-style animation
    while (1) {
        clear_screen();

        // Print the pattern
        for (int level = 1; level <= MAX_LEVELS; level++) {
            print_pattern(level);
            usleep(DELAY); // Pause for a moment to create an animation effect
        }

        // Reverse the pattern
        for (int level = MAX_LEVELS; level >= 1; level--) {
            print_pattern(level);
            usleep(DELAY); // Pause for a moment to create an animation effect
        }

        // Pause before the next animation cycle
        printf("Press Ctrl+C to exit...\n");
        usleep(500000); // 0.5 second pause
    }

    return 0;
}