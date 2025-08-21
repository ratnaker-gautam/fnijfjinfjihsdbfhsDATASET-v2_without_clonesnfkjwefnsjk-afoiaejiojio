//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024
#define MAX_PIXEL_VALUE 255

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_WIDTH][MAX_HEIGHT];
} Image;

void load_image(const char *filename, Image *image) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "The world has gone dark! Unable to open the file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    fscanf(file, "P6\n%d %d\n255\n", &(image->width), &(image->height));
    fread(image->pixels, sizeof(Pixel), image->width * image->height, file);
    fclose(file);
}

void save_image(const char *filename, Image *image) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "The wasteland is unforgiving! Cannot save to %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    fprintf(file, "P6\n%d %d\n255\n", image->width, image->height);
    fwrite(image->pixels, sizeof(Pixel), image->width * image->height, file);
    fclose(file);
}

void flip_image(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width / 2; x++) {
            Pixel temp = image->pixels[x][y];
            image->pixels[x][y] = image->pixels[image->width - 1 - x][y];
            image->pixels[image->width - 1 - x][y] = temp;
        }
    }
}

void adjust_brightness(Image *image, int adjustment) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            image->pixels[x][y].r = (image->pixels[x][y].r + adjustment > MAX_PIXEL_VALUE) ? MAX_PIXEL_VALUE : 
                                     (image->pixels[x][y].r + adjustment < 0) ? 0 : 
                                     image->pixels[x][y].r + adjustment;

            image->pixels[x][y].g = (image->pixels[x][y].g + adjustment > MAX_PIXEL_VALUE) ? MAX_PIXEL_VALUE : 
                                     (image->pixels[x][y].g + adjustment < 0) ? 0 : 
                                     image->pixels[x][y].g + adjustment;

            image->pixels[x][y].b = (image->pixels[x][y].b + adjustment > MAX_PIXEL_VALUE) ? MAX_PIXEL_VALUE : 
                                     (image->pixels[x][y].b + adjustment < 0) ? 0 : 
                                     image->pixels[x][y].b + adjustment;
        }
    }
}

void adjust_contrast(Image *image, float factor) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            image->pixels[x][y].r = (image->pixels[x][y].r - 128) * factor + 128 < 0 ? 0 : 
                                     (image->pixels[x][y].r - 128) * factor + 128 > MAX_PIXEL_VALUE ? MAX_PIXEL_VALUE : 
                                     (image->pixels[x][y].r - 128) * factor + 128;

            image->pixels[x][y].g = (image->pixels[x][y].g - 128) * factor + 128 < 0 ? 0 : 
                                     (image->pixels[x][y].g - 128) * factor + 128 > MAX_PIXEL_VALUE ? MAX_PIXEL_VALUE : 
                                     (image->pixels[x][y].g - 128) * factor + 128;

            image->pixels[x][y].b = (image->pixels[x][y].b - 128) * factor + 128 < 0 ? 0 : 
                                     (image->pixels[x][y].b - 128) * factor + 128 > MAX_PIXEL_VALUE ? MAX_PIXEL_VALUE : 
                                     (image->pixels[x][y].b - 128) * factor + 128;
        }
    }
}

void print_menu() {
    printf("In the ruins of civilization, what shall you do?\n");
    printf("1. Flip the cursed image\n");
    printf("2. Adjust the brightness of despair\n");
    printf("3. Adjust the contrast of hope\n");
    printf("0. Exit\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "No image file to salvage! Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Image image;
    load_image(argv[1], &image);
    int choice;
    while (1) {
        print_menu();
        printf("Your choice (0-3): ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                flip_image(&image);
                printf("You have flipped the image into a mirror of the wasteland!\n");
                break;
            case 2: {
                int brightness;
                printf("Enter brightness adjustment (-255 to 255): ");
                scanf("%d", &brightness);
                adjust_brightness(&image, brightness);
                printf("The brightness of decay has been altered!\n");
                break;
            }
            case 3: {
                float contrast;
                printf("Enter contrast adjustment (0.0 to 3.0): ");
                scanf("%f", &contrast);
                adjust_contrast(&image, contrast);
                printf("You have invoked the shadow and light!\n");
                break;
            }
            case 0:
                save_image("salvaged_image.ppm", &image);
                printf("The image of your struggles has been saved.\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Choices are fleeting like time in this wasteland. Try again.\n");
        }
    }
    
    return 0;
}