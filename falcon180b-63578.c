//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define BIT_DEPTH 8

// Function to generate a random number between min and max
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to generate a random image
void generate_image(unsigned char *image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        image[i] = rand_int(0, 255);
    }
}

// Function to apply watermark to the image
void watermark_image(unsigned char *image, unsigned char *watermark) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int index = i % strlen(watermark);
        int watermark_value = watermark[index];
        int image_value = image[i];
        int new_value = (image_value + watermark_value) % 256;
        image[i] = new_value;
    }
}

// Function to save the image to a file
void save_image(unsigned char *image, char *filename) {
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: could not save image to file.\n");
        exit(1);
    }
    fwrite(image, 1, WIDTH * HEIGHT, file);
    fclose(file);
}

int main() {
    srand(time(NULL));

    // Generate random image
    unsigned char image[WIDTH * HEIGHT];
    generate_image(image);

    // Generate random watermark
    char watermark[10] = "Watermark";
    for (int i = 0; i < strlen(watermark); i++) {
        watermark[i] = rand_int(0, 255);
    }

    // Apply watermark to image
    watermark_image(image, watermark);

    // Save watermarked image to file
    char filename[100] = "watermarked_image.bmp";
    save_image(image, filename);

    printf("Watermarked image saved to file %s.\n", filename);

    return 0;
}