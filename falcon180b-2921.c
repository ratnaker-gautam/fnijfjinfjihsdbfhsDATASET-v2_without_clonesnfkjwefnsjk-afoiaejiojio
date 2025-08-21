//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define SIZE 512

int main(int argc, char *argv[]) {
    int i, j, k, l;
    int x, y;
    int count = 0;
    int image[SIZE][SIZE];
    int watermark[SIZE][SIZE];
    FILE *fp;

    // Read the image file
    fp = fopen("image.bmp", "rb");
    if (fp == NULL) {
        printf("Error: Cannot open image file.\n");
        exit(1);
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            fread(&image[i][j], sizeof(int), 1, fp);
        }
    }

    fclose(fp);

    // Generate the watermark
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (image[i][j] == 0) {
                watermark[i][j] = rand() % 256;
            } else {
                watermark[i][j] = image[i][j];
            }
        }
    }

    // Embed the watermark
    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            if (watermark[i][j] == 0) {
                continue;
            }

            x = i * 8;
            y = j * 8;

            for (k = 0; k < 8; k++) {
                for (l = 0; l < 8; l++) {
                    if (image[(i * 8 + k) / 2][(j * 8 + l) / 2] == 0) {
                        image[(i * 8 + k) / 2][(j * 8 + l) / 2] = watermark[i][j];
                        count++;
                    }
                }
            }
        }
    }

    printf("Watermark embedded successfully: %d pixels.\n", count);

    // Save the watermarked image
    fp = fopen("watermarked.bmp", "wb");
    if (fp == NULL) {
        printf("Error: Cannot open output file.\n");
        exit(1);
    }

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            fwrite(&image[i][j], sizeof(int), 1, fp);
        }
    }

    fclose(fp);

    return 0;
}