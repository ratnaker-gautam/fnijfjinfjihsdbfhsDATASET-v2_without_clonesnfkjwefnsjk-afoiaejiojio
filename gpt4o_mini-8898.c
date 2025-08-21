//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 16
#define HEIGHT 8

// Represent each pixel with a character
void draw_pixel(char canvas[HEIGHT][WIDTH], int x, int y, char c) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = c;
    }
}

// Initialize the canvas with spaces
void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            canvas[y][x] = ' ';
        }
    }
}

// Function to print the canvas to the console
void print_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", canvas[y][x]);
        }
        printf("\n");
    }
}

// Create a smiling face in the pixel art
void create_smiling_face(char canvas[HEIGHT][WIDTH]) {
    // Draw Face Outline
    for (int x = 4; x < 12; x++) {
        draw_pixel(canvas, x, 1, '*');
        draw_pixel(canvas, x, 6, '*');
    }
    draw_pixel(canvas, 4, 1, '*'); 
    draw_pixel(canvas, 4, 6, '*'); 
    draw_pixel(canvas, 11, 1, '*'); 
    draw_pixel(canvas, 11, 6, '*'); 
    
    // Draw Eyes
    draw_pixel(canvas, 6, 3, 'o'); 
    draw_pixel(canvas, 9, 3, 'o'); 

    // Draw Smile
    for (int x = 5; x <= 10; x++) {
        draw_pixel(canvas, x, 5, '-'); 
    }
}

// Function to create a gratitude message
void create_gratitude_message(char canvas[HEIGHT][WIDTH]) {
    const char *message = "Thank You!";
    size_t len = strlen(message);
    for (size_t i = 0; i < len && i < WIDTH; i++) {
        draw_pixel(canvas, i + 1, HEIGHT - 1, message[i]);
    }
}

// Program execution starts here
int main() {
    char canvas[HEIGHT][WIDTH];

    // Initialize the canvas
    initialize_canvas(canvas);

    // Create smiling face
    create_smiling_face(canvas);

    // Create gratitude message
    create_gratitude_message(canvas);

    // Print the canvas
    print_canvas(canvas);
    
    return 0;
}