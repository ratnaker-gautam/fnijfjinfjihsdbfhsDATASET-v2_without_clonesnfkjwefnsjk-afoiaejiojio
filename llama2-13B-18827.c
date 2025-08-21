//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define the image dimensions
#define WIDTH 640
#define HEIGHT 480

// Define the image pixels format
typedef struct {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
} pixel;

// Define the image data structure
typedef struct {
    pixel pixels[WIDTH * HEIGHT];
} image;

// Function to read an image file
image read_image(const char *filename) {
    // Open the image file in binary mode
    FILE *file = fopen(filename, "rb");

    // Check if the file is valid
    if (file == NULL) {
        printf("Error: Unable to open %s\n", filename);
        return;
    }

    // Read the image data
    image img;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel pixel;
            fread(&pixel, sizeof(pixel), 1, file);
            img.pixels[y * WIDTH + x] = pixel;
        }
    }

    // Close the file
    fclose(file);

    return img;
}

// Function to draw a line on the image
void draw_line(image *img, int x1, int y1, int x2, int y2) {
    // Calculate the slope and y-intercept of the line
    int slope = (y2 - y1) / (x2 - x1);
    int y_intercept = y1 - slope * x1;

    // Draw the line pixel by pixel
    for (int x = x1; x <= x2; x++) {
        int y = y_intercept + slope * x;
        img->pixels[y * WIDTH + x].red = 255;
        img->pixels[y * WIDTH + x].green = 0;
        img->pixels[y * WIDTH + x].blue = 0;
    }
}

// Function to draw a rectangle on the image
void draw_rectangle(image *img, int x, int y, int width, int height) {
    // Draw the top and bottom lines of the rectangle
    draw_line(img, x, y, x + width, y);
    draw_line(img, x, y + height, x + width, y + height);

    // Draw the left and right lines of the rectangle
    draw_line(img, x, y, x, y + height);
    draw_line(img, x + width, y, x + width, y + height);
}

// Function to draw a circle on the image
void draw_circle(image *img, int x, int y, int radius) {
    int f = 1 - radius;
    for (int x = 0; x <= WIDTH; x++) {
        for (int y = 0; y <= HEIGHT; y++) {
            int distance = sqrt((x - x) * (x - x) + (y - y) * (y - y));
            if (distance <= radius) {
                img->pixels[y * WIDTH + x].red = 255;
                img->pixels[y * WIDTH + x].green = 0;
                img->pixels[y * WIDTH + x].blue = 0;
            } else {
                img->pixels[y * WIDTH + x].red = f * (distance - radius) / (2 * radius);
                img->pixels[y * WIDTH + x].green = f * (distance - radius) / (2 * radius);
                img->pixels[y * WIDTH + x].blue = f * (distance - radius) / (2 * radius);
            }
        }
    }
}

// Function to display the image
void display_image(image img) {
    // Open the image file in binary mode
    FILE *file = fopen("output.bmp", "wb");

    // Write the image data to the file
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            pixel pixel = img.pixels[y * WIDTH + x];
            fwrite(&pixel, sizeof(pixel), 1, file);
        }
    }

    // Close the file
    fclose(file);
}

int main() {
    // Read the image file
    image img = read_image("image.bmp");

    // Draw a rectangle on the image
    draw_rectangle(&img, 100, 100, 200, 100);

    // Draw a circle on the image
    draw_circle(&img, 250, 250, 50);

    // Display the image
    display_image(img);

    return 0;
}