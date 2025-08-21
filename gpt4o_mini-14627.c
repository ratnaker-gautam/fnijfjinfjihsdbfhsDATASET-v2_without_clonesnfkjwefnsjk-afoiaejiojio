//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define HEART_WIDTH 7
#define HEART_HEIGHT 6

void generate_landscape(char screen[HEIGHT][WIDTH]);
void print_screen(char screen[HEIGHT][WIDTH]);
void draw_heart(int y_offset, char screen[HEIGHT][WIDTH]);
void clear_screen(char screen[HEIGHT][WIDTH]);

int main() {
    char screen[HEIGHT][WIDTH];

    // Seed the random number generator
    srand(time(NULL));

    // Fill the screen with empty spaces
    clear_screen(screen);
    
    // Generate a simple landscape
    generate_landscape(screen);
    
    // Draw a heart in gratitude
    draw_heart(5, screen);

    // Print the final pixel art to the screen
    print_screen(screen);

    return 0;
}

void clear_screen(char screen[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            screen[i][j] = ' '; // Fill the screen with spaces
        }
    }
}

void generate_landscape(char screen[HEIGHT][WIDTH]) {
    for (int i = HEIGHT / 2; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            // Randomly choose whether to put a character in the landscape
            if (rand() % 10 < 3) { // 30% chance of generating a landscape character
                screen[i][j] = '.';
            } else {
                screen[i][j] = ' '; // Empty space
            }
        }
    }
}

void draw_heart(int y_offset, char screen[HEIGHT][WIDTH]) {
    const char *heart[HEART_HEIGHT] = {
        "  **  **  ",
        " *  **  * ",
        " *       * ",
        "  *     *  ",
        "   *   *   ",
        "    * *    "
    };

    for (int i = 0; i < HEART_HEIGHT; i++) {
        for (int j = 0; j < HEART_WIDTH; j++) {
            if (heart[i][j] != ' ') {
                screen[y_offset + i][WIDTH / 2 - HEART_WIDTH / 2 + j] = heart[i][j];
            }
        }
    }
}

void print_screen(char screen[HEIGHT][WIDTH]) {
    printf("\033[H\033[J"); // Clear the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            char pixel = screen[i][j];
            // Optional: change colors based on certain conditions
            if (pixel == '.') {
                printf("\033[32m"); // Green for landscape
            } else if (pixel == '*') {
                printf("\033[31m"); // Red for heart
            } else {
                printf("\033[0m"); // Default color for empty spaces
            }
            putchar(pixel);
        }
        putchar('\n');
    }
    printf("\033[0m"); // Reset color
    printf("Thank you for using the Pixel Art Generator!\n");
}