//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024
#define MAX_COLOR_VALUE 255

typedef struct {
    uint8_t r;
    uint8_t g;
    uint8_t b;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void load_image(const char *filename, Image *img);
void save_image(const char *filename, Image *img);
void flip_image(Image *img);
void change_brightness(Image *img, int value);
void change_contrast(Image *img, float factor);
void display_image_info(Image *img);

int main() {
    Image img;
    char input_filename[100];
    char output_filename[100];
    int choice;
    int brightness_value;
    float contrast_factor;

    printf("Enter input image filename (ppm format): ");
    scanf("%s", input_filename);
    load_image(input_filename, &img);
    display_image_info(&img);

    do {
        printf("\n--- Image Processing Menu ---\n");
        printf("1. Flip Image\n");
        printf("2. Change Brightness\n");
        printf("3. Change Contrast\n");
        printf("4. Save Image\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                flip_image(&img);
                printf("Image flipped!\n");
                break;
            case 2:
                printf("Enter brightness adjustment (-255 to 255): ");
                scanf("%d", &brightness_value);
                change_brightness(&img, brightness_value);
                printf("Brightness changed!\n");
                break;
            case 3:
                printf("Enter contrast factor (e.g. 1.0 for no change): ");
                scanf("%f", &contrast_factor);
                change_contrast(&img, contrast_factor);
                printf("Contrast changed!\n");
                break;
            case 4:
                printf("Enter output image filename (ppm format): ");
                scanf("%s", output_filename);
                save_image(output_filename, &img);
                printf("Image saved as %s\n", output_filename);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}

void load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Could not open the file");
        exit(EXIT_FAILURE);
    }

    char format[3];
    fscanf(file, "%2s", format);
    if (strcmp(format, "P6") != 0) {
        fprintf(stderr, "Unsupported file format. Use P6 (binary ppm).\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    fscanf(file, "%d %d", &img->width, &img->height);
    int max_color_value;
    fscanf(file, "%d", &max_color_value);

    fread(img->pixels, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

void save_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Could not open the file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "P6\n");
    fprintf(file, "%d %d\n", img->width, img->height);
    fprintf(file, "%d\n", MAX_COLOR_VALUE);
    
    fwrite(img->pixels, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

void flip_image(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width / 2; x++) {
            Pixel temp = img->pixels[y][x];
            img->pixels[y][x] = img->pixels[y][img->width - 1 - x];
            img->pixels[y][img->width - 1 - x] = temp;
        }
    }
}

void change_brightness(Image *img, int value) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = (uint8_t) fmin(fmax(0, img->pixels[y][x].r + value), MAX_COLOR_VALUE);
            img->pixels[y][x].g = (uint8_t) fmin(fmax(0, img->pixels[y][x].g + value), MAX_COLOR_VALUE);
            img->pixels[y][x].b = (uint8_t) fmin(fmax(0, img->pixels[y][x].b + value), MAX_COLOR_VALUE);
        }
    }
}

void change_contrast(Image *img, float factor) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = (uint8_t) fmin(fmax(0, factor * (img->pixels[y][x].r - 128) + 128), MAX_COLOR_VALUE);
            img->pixels[y][x].g = (uint8_t) fmin(fmax(0, factor * (img->pixels[y][x].g - 128) + 128), MAX_COLOR_VALUE);
            img->pixels[y][x].b = (uint8_t) fmin(fmax(0, factor * (img->pixels[y][x].b - 128) + 128), MAX_COLOR_VALUE);
        }
    }
}

void display_image_info(Image *img) {
    printf("Loaded Image: %d x %d pixels\n", img->width, img->height);
}