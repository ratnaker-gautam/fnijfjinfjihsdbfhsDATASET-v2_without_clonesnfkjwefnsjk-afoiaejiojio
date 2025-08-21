//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    int width;
    int height;
    unsigned char pixels[MAX_WIDTH][MAX_HEIGHT];
} Image;

// Function to load PGM image
int loadImage(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        return 0;
    }

    char format[3];
    fscanf(file, "%s", format);
    if (strcmp(format, "P5") != 0) {
        fprintf(stderr, "Unsupported image format!\n");
        fclose(file);
        return 0;
    }

    fscanf(file, "%d %d", &img->width, &img->height);
    int maxval;
    fscanf(file, "%d", &maxval);
    fgetc(file); // Consume newline

    fread(img->pixels, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
    return 1;
}

// Function to save PGM image
void saveImage(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    fprintf(file, "P5\n%d %d\n255\n", img->width, img->height);
    fwrite(img->pixels, sizeof(unsigned char), img->width * img->height, file);
    fclose(file);
}

// Function to flip the image vertically
void flipImage(Image *img) {
    unsigned char temp;
    for (int y = 0; y < img->height / 2; ++y) {
        for (int x = 0; x < img->width; ++x) {
            temp = img->pixels[x][y];
            img->pixels[x][y] = img->pixels[x][img->height - 1 - y];
            img->pixels[x][img->height - 1 - y] = temp;
        }
    }
}

// Function to adjust brightness
void adjustBrightness(Image *img, int value) {
    int new_value;
    for (int y = 0; y < img->height; ++y) {
        for (int x = 0; x < img->width; ++x) {
            new_value = img->pixels[x][y] + value;
            img->pixels[x][y] = (new_value < 0) ? 0 : (new_value > 255) ? 255 : new_value;
        }
    }
}

// Function to adjust contrast
void adjustContrast(Image *img, double factor) {
    int new_value;
    for (int y = 0; y < img->height; ++y) {
        for (int x = 0; x < img->width; ++x) {
            new_value = (int)((img->pixels[x][y] - 128) * factor + 128);
            img->pixels[x][y] = (new_value < 0) ? 0 : (new_value > 255) ? 255 : new_value;
        }
    }
}

// Player's action
void playerAction(Image *img) {
    int choice;
    printf("Choose an operation:\n1. Flip Image\n2. Adjust Brightness\n3. Adjust Contrast\n4. Exit\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            flipImage(img);
            printf("Image Flipped!\n");
            break;
        case 2:
            {
                int brightness;
                printf("Enter brightness adjustment (-255 to 255): ");
                scanf("%d", &brightness);
                adjustBrightness(img, brightness);
                printf("Brightness adjusted!\n");
                break;
            }
        case 3:
            {
                double contrast;
                printf("Enter contrast factor (0.0 - 3.0): ");
                scanf("%lf", &contrast);
                adjustContrast(img, contrast);
                printf("Contrast adjusted!\n");
                break;
            }
        case 4:
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice! Please try again.\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.pgm> <output.pgm>\n", argv[0]);
        return 1;
    }

    Image img;

    if (!loadImage(argv[1], &img)) {
        return 1;
    }

    while (1) {
        playerAction(&img);
    }

    saveImage(argv[2], &img);
    return 0;
}