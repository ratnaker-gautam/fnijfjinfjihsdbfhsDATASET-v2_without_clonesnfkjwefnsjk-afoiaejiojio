//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4
#define YELLOW 5
#define CYAN 6
#define MAGENTA 7

// Define image dimensions
#define WIDTH 800
#define HEIGHT 600

// Define struct for pixel data
typedef struct {
    int x;
    int y;
    int color;
} Pixel;

// Function to print a pixel
void print_pixel(Pixel pixel) {
    printf("\033[48;2;%d;%d;%dm ", pixel.color * 16 + 30, pixel.x, pixel.y);
}

// Function to print the image
void print_image(Pixel* pixels, int size) {
    for (int i = 0; i < size; i++) {
        print_pixel(pixels[i]);
    }
}

// Function to generate random pixel data
void generate_pixels(Pixel* pixels, int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        pixels[i].x = rand() % WIDTH;
        pixels[i].y = rand() % HEIGHT;
        pixels[i].color = rand() % 8;
    }
}

// Function to save image to file
void save_image(Pixel* pixels, int size, char* filename) {
    FILE* file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error: could not save image to file.\n");
        exit(1);
    }

    for (int i = 0; i < size; i++) {
        fprintf(file, "\033[48;2;%d;%d;%dm ", pixels[i].color * 16 + 30, pixels[i].x, pixels[i].y);
    }

    fclose(file);
}

// Main function
int main() {
    // Initialize image data
    Pixel pixels[WIDTH * HEIGHT];
    generate_pixels(pixels, WIDTH * HEIGHT);

    // Print image
    print_image(pixels, WIDTH * HEIGHT);

    // Save image to file
    char filename[100];
    printf("Enter filename: ");
    scanf("%s", filename);
    save_image(pixels, WIDTH * HEIGHT, filename);

    return 0;
}