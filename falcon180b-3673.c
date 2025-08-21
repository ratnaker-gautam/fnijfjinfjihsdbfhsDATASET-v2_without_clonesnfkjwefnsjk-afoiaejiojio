//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480
#define IMAGE_SIZE (WIDTH * HEIGHT)
#define NB_PIXELS (IMAGE_SIZE * 3)

int main() {
    // Generate a random watermark image
    int watermark[WIDTH][HEIGHT];
    srand(time(NULL));
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            watermark[i][j] = rand() % 256;
        }
    }

    // Read the input image
    FILE *input_file = fopen("input.bmp", "rb");
    if (input_file == NULL) {
        printf("Error: input file not found.\n");
        return 1;
    }
    unsigned char input_image[NB_PIXELS];
    fread(input_image, sizeof(unsigned char), NB_PIXELS, input_file);
    fclose(input_file);

    // Convert the input image to grayscale
    int gray_image[WIDTH][HEIGHT];
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int index = (j * WIDTH + i) * 3;
            int gray = (input_image[index] + input_image[index + 1] + input_image[index + 2]) / 3;
            gray_image[i][j] = gray;
        }
    }

    // Embed the watermark in the image
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            int index = (j * WIDTH + i) * 3;
            int gray = gray_image[i][j];
            int watermark_gray = watermark[i][j];
            int diff = abs(gray - watermark_gray);
            if (diff > 0) {
                int factor = diff / 8;
                if (gray > watermark_gray) {
                    input_image[index] += factor;
                } else {
                    input_image[index] -= factor;
                }
            }
        }
    }

    // Save the watermarked image
    FILE *output_file = fopen("output.bmp", "wb");
    if (output_file == NULL) {
        printf("Error: output file could not be created.\n");
        return 1;
    }
    fwrite(input_image, sizeof(unsigned char), NB_PIXELS, output_file);
    fclose(output_file);

    printf("Watermarking completed successfully.\n");
    return 0;
}