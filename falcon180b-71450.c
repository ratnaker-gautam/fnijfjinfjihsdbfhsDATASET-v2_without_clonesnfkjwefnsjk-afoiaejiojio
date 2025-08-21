//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Define the color palette
#define BLACK 0x000000
#define WHITE 0xFFFFFF
#define RED 0xFF0000
#define GREEN 0x00FF00
#define BLUE 0x0000FF
#define YELLOW 0xFFFF00
#define MAGENTA 0xFF00FF
#define CYAN 0x00FFFF

// Define the pixel array
unsigned int pixel_array[WIDTH][HEIGHT];

// Function to initialize the pixel array with random colors
void initialize_pixel_array() {
    srand(time(NULL));
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            int color = rand() % 7;
            switch (color) {
                case 0:
                    pixel_array[x][y] = BLACK;
                    break;
                case 1:
                    pixel_array[x][y] = WHITE;
                    break;
                case 2:
                    pixel_array[x][y] = RED;
                    break;
                case 3:
                    pixel_array[x][y] = GREEN;
                    break;
                case 4:
                    pixel_array[x][y] = BLUE;
                    break;
                case 5:
                    pixel_array[x][y] = YELLOW;
                    break;
                case 6:
                    pixel_array[x][y] = MAGENTA;
                    break;
            }
        }
    }
}

// Function to print the pixel array as ASCII art
void print_pixel_array() {
    for (int x = 0; x < WIDTH; x++) {
        for (int y = 0; y < HEIGHT; y++) {
            printf("%06X ", pixel_array[x][y]);
        }
        printf("\n");
    }
}

// Main function
int main() {
    initialize_pixel_array();
    print_pixel_array();
    return 0;
}