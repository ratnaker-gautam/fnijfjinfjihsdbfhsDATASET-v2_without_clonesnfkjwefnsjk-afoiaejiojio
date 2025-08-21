//Falcon2-11B DATASET v1.0 Category: Image Editor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 2000

typedef struct {
    int width;
    int height;
    int color[MAX_SIZE];
} image;

int main() {
    // Create a new image
    image img;
    img.width = 100;
    img.height = 100;
    img.color[0] = 255;
    img.color[1] = 0;
    img.color[2] = 0;
    img.color[3] = 255;

    // Print the image
    printf("Size: %dx%d\n", img.width, img.height);
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            printf("%d ", img.color[y*img.width + x]);
        }
        printf("\n");
    }

    // Add some noise to the image
    int noise = rand() % 256;
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            img.color[y*img.width + x] += noise;
            if (img.color[y*img.width + x] > 255) {
                img.color[y*img.width + x] = 255;
            }
            if (img.color[y*img.width + x] < 0) {
                img.color[y*img.width + x] = 0;
            }
        }
    }

    // Print the modified image
    printf("Modified: ");
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            printf("%d ", img.color[y*img.width + x]);
        }
        printf("\n");
    }

    // Save the modified image
    char filename[20];
    sprintf(filename, "modified.img");
    FILE *fp = fopen(filename, "wb");
    fwrite(&img, sizeof(img), 1, fp);
    fclose(fp);

    printf("Image saved as %s\n", filename);

    return 0;
}