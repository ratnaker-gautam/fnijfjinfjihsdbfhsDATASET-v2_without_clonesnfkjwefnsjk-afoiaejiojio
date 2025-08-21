//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

void load_image(const char* filename, Image* img) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "The ruins hold secrets untold... Cannot Open Image!\n");
        exit(EXIT_FAILURE);
    }
    fread(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void save_image(const char* filename, Image* img) {
    FILE* fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "The shadows loom larger... Cannot Save Image!\n");
        exit(EXIT_FAILURE);
    }
    fwrite(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, fp);
    fclose(fp);
}

void flip_image(Image* img) {
    Image temp;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            temp.pixels[y][x] = img->pixels[y][WIDTH - 1 - x];
        }
    }
    memcpy(img->pixels, temp.pixels, sizeof(temp.pixels));
}

void adjust_brightness(Image* img, int value) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (uint8_t) (img->pixels[y][x].r + value < 255 ? img->pixels[y][x].r + value : 255);
            img->pixels[y][x].g = (uint8_t) (img->pixels[y][x].g + value < 255 ? img->pixels[y][x].g + value : 255);
            img->pixels[y][x].b = (uint8_t) (img->pixels[y][x].b + value < 255 ? img->pixels[y][x].b + value : 255);
        }
    }
}

void adjust_contrast(Image* img, float factor) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (uint8_t) (factor * (img->pixels[y][x].r - 128) + 128);
            img->pixels[y][x].g = (uint8_t) (factor * (img->pixels[y][x].g - 128) + 128);
            img->pixels[y][x].b = (uint8_t) (factor * (img->pixels[y][x].b - 128) + 128);
        }
    }
}

void print_menu() {
    printf("Amidst the ashes...\n");
    printf("1. Flip Image\n");
    printf("2. Adjust Brightness\n");
    printf("3. Adjust Contrast\n");
    printf("4. Exit\n");
}

int main(void) {
    Image img;
    char filename[256];

    printf("Whispers of the past, which image shall we recover from the void?\n");
    scanf("%s", filename);
    
    load_image(filename, &img);

    int choice;
    while (1) {
        print_menu();
        printf("Choose your path: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                flip_image(&img);
                printf("The spectres of light shift... the image is flipped!\n");
                break;
            case 2: {
                int brightness;
                printf("Enter brightness adjustment (-255 to 255): ");
                scanf("%d", &brightness);
                adjust_brightness(&img, brightness);
                printf("Brighten the gloom, the world is now: %s!\n", brightness >= 0 ? "blooming" : "dimmer");
                break;
            }
            case 3: {
                float contrast;
                printf("Enter contrast factor (0.0 to 2.0): ");
                scanf("%f", &contrast);
                adjust_contrast(&img, contrast);
                printf("Stretching the limits of perception... contrast altered!\n");
                break;
            }
            case 4:
                printf("Fleeing into the darkness...\n");
                exit(EXIT_SUCCESS);
            default:
                printf("A curse upon the unaware... Invalid choice!\n");
        }

        printf("Where shall we send this new vision? (output.bmp): ");
        scanf("%s", filename);
        save_image(filename, &img);
        printf("A fleeting memento of a world lost...\n");
    }

    return 0;
}