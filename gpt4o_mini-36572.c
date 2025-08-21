//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 10
#define HEIGHT 10

void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    // Initialize the canvas with spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            canvas[i][j] = ' ';
        }
    }
}

void draw_smiley_face(char canvas[HEIGHT][WIDTH]) {
    // Create a smiley face pattern using ASCII characters
    canvas[1][3] = 'O'; // Left eye
    canvas[1][6] = 'O'; // Right eye
    canvas[4][4] = '_'; // Mouth
    canvas[4][5] = '_'; 
    canvas[5][3] = '/'; // Left mouth
    canvas[5][6] = '\\'; // Right mouth
    canvas[2][2] = '/'; // Left cheek
    canvas[2][7] = '\\'; // Right cheek
    canvas[0][0] = '-'; // Outline
    canvas[0][9] = '-';
    canvas[9][0] = '-';
    canvas[9][9] = '-';
    for(int i = 0; i < 10; i++) {
        canvas[0][i] = '-'; // Top boundary
        canvas[9][i] = '-'; // Bottom boundary
        canvas[i][0] = '|'; // Left boundary
        canvas[i][9] = '|'; // Right boundary
    }
}

void print_canvas(char canvas[HEIGHT][WIDTH]) {
    // Print the canvas to the terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(canvas[i][j]);
        }
        putchar('\n');
    }
}

void clear_screen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

int main() {
    char canvas[HEIGHT][WIDTH];

    initialize_canvas(canvas);
    draw_smiley_face(canvas);
    
    while (1) {
        clear_screen();
        print_canvas(canvas);
        usleep(500000); // Sleep for 500 milliseconds
    }

    return 0;
}