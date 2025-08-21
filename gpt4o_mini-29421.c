//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define HEIGHT 10
#define WIDTH 10

void generate_pixel_art(char canvas[HEIGHT][WIDTH]) {
    // Clear canvas with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }

    // Create a smiley face pattern
    canvas[1][2] = '*'; // Left Eye
    canvas[1][7] = '*'; // Right Eye
    canvas[4][4] = 'o'; // Mouth Corner Left
    canvas[4][5] = ' '; // Mouth Middle
    canvas[4][6] = 'o'; // Mouth Corner Right

    // Randomly fill some background patterns
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (canvas[i][j] == ' ') {
                int rand_choice = rand() % 10; // Random choice for background
                if (rand_choice < 2) {
                    canvas[i][j] = '.';
                } else if (rand_choice < 4) {
                    canvas[i][j] = '+';
                } else if (rand_choice < 6) {
                    canvas[i][j] = '-';
                } else if (rand_choice < 8) {
                    canvas[i][j] = '#';
                }
            }
        }
    }
}

void display_pixel_art(char canvas[HEIGHT][WIDTH]) {
    printf("\nGenerated Pixel Art:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", canvas[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    char canvas[HEIGHT][WIDTH];

    generate_pixel_art(canvas);
    display_pixel_art(canvas);

    return 0;
}