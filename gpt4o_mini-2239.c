//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 640
#define HEIGHT 480

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

void flip_horizontal(Image *img) {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH / 2; x++) {
            Pixel temp = img->pixels[y][x];
            img->pixels[y][x] = img->pixels[y][WIDTH - 1 - x];
            img->pixels[y][WIDTH - 1 - x] = temp;
        }
    }
}

void adjust_brightness(Image *img, int change) {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (img->pixels[y][x].r + change > 255) ? 255 : (img->pixels[y][x].r + change < 0) ? 0 : img->pixels[y][x].r + change;
            img->pixels[y][x].g = (img->pixels[y][x].g + change > 255) ? 255 : (img->pixels[y][x].g + change < 0) ? 0 : img->pixels[y][x].g + change;
            img->pixels[y][x].b = (img->pixels[y][x].b + change > 255) ? 255 : (img->pixels[y][x].b + change < 0) ? 0 : img->pixels[y][x].b + change;
        }
    }
}

void adjust_contrast(Image *img, float factor) {
    for(int y = 0; y < HEIGHT; y++) {
        for(int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (uint8_t)(img->pixels[y][x].r * factor);
            img->pixels[y][x].g = (uint8_t)(img->pixels[y][x].g * factor);
            img->pixels[y][x].b = (uint8_t)(img->pixels[y][x].b * factor);
        }
    }
}

void load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "The ruins held nothing but darkness. Cannot open file: %s\n", filename);
        exit(1);
    }
    fread(img, sizeof(Image), 1, file);
    fclose(file);
}

void save_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "In this desolate world, we failed to save: %s\n", filename);
        exit(1);
    }
    fwrite(img, sizeof(Image), 1, file);
    fclose(file);
}

void display_menu() {
    printf("=== Post-Apocalyptic Image Manipulator ===\n");
    printf("1. Flip Horizontal\n");
    printf("2. Adjust Brightness\n");
    printf("3. Adjust Contrast\n");
    printf("4. Exit\n");
    printf("===========================================\n");
}

int main() {
    Image img;
    load_image("input.dat", &img);

    int choice = 0;
    while (choice != 4) {
        display_menu();
        printf("Choose your fate: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                flip_horizontal(&img);
                printf("The shadows dance on the walls, your image has been flipped.\n");
                break;
            case 2: {
                int brightness;
                printf("Enter brightness adjustment (-255 to 255): ");
                scanf("%d", &brightness);
                adjust_brightness(&img, brightness);
                printf("A hint of light returns, brightness adjusted.\n");
                break;
            }
            case 3: {
                float contrast;
                printf("Enter contrast adjustment (0.0 to 2.0): ");
                scanf("%f", &contrast);
                adjust_contrast(&img, contrast);
                printf("The colors scream again, contrast adjusted.\n");
                break;
            }
            case 4:
                printf("The journey ends here... for now.\n");
                break;
            default:
                printf("The echoes of indecision fill the air.\n");
        }
    }

    save_image("output.dat", &img);
    printf("The remnants of your image have been saved to output.dat. Farewell.\n");

    return 0;
}