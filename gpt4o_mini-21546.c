//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void loadImage(const char *filename, Image *image) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Unable to open file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fscanf(file, "P6\n%d %d\n255\n", &image->width, &image->height);
    fread(image->pixels, sizeof(Pixel), image->width * image->height, file);
    fclose(file);
}

void saveImage(const char *filename, Image *image) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: Unable to save file %s\n", filename);
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P6\n%d %d\n255\n", image->width, image->height);
    fwrite(image->pixels, sizeof(Pixel), image->width * image->height, file);
    fclose(file);
}

void invertColors(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            image->pixels[y][x].r = 255 - image->pixels[y][x].r;
            image->pixels[y][x].g = 255 - image->pixels[y][x].g;
            image->pixels[y][x].b = 255 - image->pixels[y][x].b;
        }
    }
}

void grayscale(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            unsigned char gray = 0.3 * image->pixels[y][x].r + 0.59 * image->pixels[y][x].g + 0.11 * image->pixels[y][x].b;
            image->pixels[y][x].r = gray;
            image->pixels[y][x].g = gray;
            image->pixels[y][x].b = gray;
        }
    }
}

void blurImage(Image *image) {
    Pixel temp[MAX_HEIGHT][MAX_WIDTH];

    for (int y = 1; y < image->height - 1; y++) {
        for (int x = 1; x < image->width - 1; x++) {
            int r = 0, g = 0, b = 0;
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    r += image->pixels[y + ky][x + kx].r;
                    g += image->pixels[y + ky][x + kx].g;
                    b += image->pixels[y + ky][x + kx].b;
                }
            }
            temp[y][x].r = r / 9;
            temp[y][x].g = g / 9;
            temp[y][x].b = b / 9;
        }
    }

    memcpy(image->pixels, temp, sizeof(temp));
}

void displayMenu() {
    printf("Image Editor Menu:\n");
    printf("1. Invert Colors\n");
    printf("2. Grayscale\n");
    printf("3. Blur\n");
    printf("4. Save Image\n");
    printf("5. Exit\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image image;
    loadImage(argv[1], &image);
    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                invertColors(&image);
                printf("Colors inverted.\n");
                break;
            case 2:
                grayscale(&image);
                printf("Image converted to grayscale.\n");
                break;
            case 3:
                blurImage(&image);
                printf("Image blurred.\n");
                break;
            case 4: {
                char outputFilename[256];
                printf("Enter output filename: ");
                scanf("%s", outputFilename);
                saveImage(outputFilename, &image);
                printf("Image saved to %s.\n", outputFilename);
                break;
            }
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return EXIT_SUCCESS;
}