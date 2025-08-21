//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

// Function to clear the console screen
void clear_screen() {
    // ANSI escape code for clearing the screen
    printf("\033[H\033[J");
}

// Function to display art in the console
void display_art() {
    printf("  *  *           _       _\n");
    printf(" *    *         | |     | |\n");
    printf(" *    *  _   _ | | ___ | |__   ___\n");
    printf("  *  *  | | | || |/ _ \\| '_ \\ / _ \\\n");
    printf("   **   | |_| || | (_) | | | |  __/\n");
    printf("        |\\__, ||_|\\___/|_| |_|\\___|\n");
    printf("        |__|_\n");
    printf("Welcome to the Artistry Program!\n\n");
}

// Function to generate a random color
const char* random_color() {
    const char* colors[] = {
        "\033[0;31m", // Red
        "\033[0;32m", // Green
        "\033[0;33m", // Yellow
        "\033[0;34m", // Blue
        "\033[0;35m", // Magenta
        "\033[0;36m", // Cyan
        "\033[0;37m", // White
    };
    return colors[rand() % 7];
}

// Function to create stars in random positions
void create_stars(int count) {
    for (int i = 0; i < count; i++) {
        int x = rand() % 80; // Random position in width (80 characters)
        int y = rand() % 20; // Random position in height (20 lines)

        // Move cursor to (x,y) using ANSI escape sequence
        printf("\033[%d;%dH%s*", y, x, random_color());
        fflush(stdout); // Ensure the output is displayed immediately
        usleep(30000); // A little delay
    }
}

// Function to simulate a screen refresh
void simulate_refresh() {
    for (int i = 0; i < 15; i++) {
        clear_screen();
        display_art();
        create_stars(100);
        usleep(100000); // Delay for a little pause between frames
    }
}

// Main function
int main() {
    srand(time(NULL)); // Seed the random number generator
    
    // Greetings
    clear_screen();
    display_art();

    printf("Generating a colorful star field...\n");
    usleep(1000000); // Pause for a moment to build excitement

    // Run the star effect for 15 cycles
    simulate_refresh();

    // End screen
    clear_screen();
    printf("Thanks for enjoying our Artistry Program!\n");
    printf("Press Enter to exit...\n");
    getchar(); // Wait for user input

    return 0;
}