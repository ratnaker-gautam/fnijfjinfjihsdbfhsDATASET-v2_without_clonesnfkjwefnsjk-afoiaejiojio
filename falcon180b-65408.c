//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 500
#define HEIGHT 500
#define MAX_VAL 255
#define THRESHOLD 10

int main() {
    int i, j, k, x, y, count = 0;
    char watermark[100] = "My Digital Watermark";
    char image[WIDTH][HEIGHT];
    int watermark_pos_x, watermark_pos_y;

    // Read the image file
    FILE *fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Could not open the image file.\n");
        exit(1);
    }

    // Read the image header
    char header[54];
    fread(header, 1, 54, fp);

    // Read the image data
    fseek(fp, 54, SEEK_SET);
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fread(&image[i][j], 1, 1, fp);
        }
    }
    fclose(fp);

    // Embed the watermark
    srand(time(NULL));
    watermark_pos_x = rand() % (WIDTH - strlen(watermark));
    watermark_pos_y = rand() % (HEIGHT - 20);

    for (i = 0; i < strlen(watermark); i++) {
        x = watermark_pos_x + i;
        y = watermark_pos_y + 20;
        if (image[y][x] < THRESHOLD) {
            image[y][x] += (int)pow(2.0, 8.0 - (double)image[y][x]);
            count++;
        }
    }

    printf("Watermark embedded successfully!\n");
    printf("Watermark position: (%d, %d)\n", watermark_pos_x, watermark_pos_y);
    printf("Number of pixels modified: %d\n", count);

    // Save the watermarked image
    fp = fopen("watermarked_image.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Could not create the watermarked image file.\n");
        exit(1);
    }

    fwrite(header, 1, 54, fp);

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            fwrite(&image[i][j], 1, 1, fp);
        }
    }

    fclose(fp);

    return 0;
}