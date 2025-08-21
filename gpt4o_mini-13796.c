//GPT-4o-mini DATASET v1.0 Category: Digital Watermarking ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 100
#define WATERMARK_VALUE 50

void generate_image(unsigned char image[HEIGHT][WIDTH]);
void add_watermark(unsigned char image[HEIGHT][WIDTH], const char* watermark);
void save_image(const char* filename, unsigned char image[HEIGHT][WIDTH]);
void print_image(unsigned char image[HEIGHT][WIDTH]);

int main() {
    unsigned char image[HEIGHT][WIDTH];

    generate_image(image);
    printf("Original Image:\n");
    print_image(image);

    const char *watermark = "WATERMARK";
    add_watermark(image, watermark);
    printf("\nImage after adding watermark:\n");
    print_image(image);

    save_image("watermarked_image.ppm", image);

    return 0;
}

void generate_image(unsigned char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (unsigned char)(rand() % 256); // Random grayscale values
        }
    }
}

void add_watermark(unsigned char image[HEIGHT][WIDTH], const char* watermark) {
    int length = 0;
    
    // Calculate the length of the watermark
    while (watermark[length] != '\0') {
        length++;
    }

    int wm_start_x = WIDTH / 20; // Start position from left
    int wm_start_y = HEIGHT / 20; // Start position from top

    // Add watermark to the image
    for (int i = 0; i < length; i++) {
        int x = wm_start_x + i * 7; // Space out the characters
        int y = wm_start_y; // Same row for watermark

        if (x < WIDTH && y < HEIGHT) {
            image[y][x] = (image[y][x] + WATERMARK_VALUE) % 256; // Modify pixel value for the watermark
        }
    }
}

void save_image(const char* filename, unsigned char image[HEIGHT][WIDTH]) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file for writing: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "P2\n%d %d\n255\n", WIDTH, HEIGHT);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            fprintf(file, "%d ", image[i][j]);
        }
        fprintf(file, "\n");
    }
    
    fclose(file);
    printf("Watermarked image saved as %s\n", filename);
}

void print_image(unsigned char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%3d ", image[i][j]);
        }
        printf("\n");
    }
}