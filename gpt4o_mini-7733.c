//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width, height;
    Pixel *data;
} Image;

// Function to load a PPM image file
Image* load_ppm(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    char buffer[16];
    fgets(buffer, sizeof(buffer), file);
    if (strcmp(buffer, "P6\n") != 0) {
        fprintf(stderr, "Not a binary PPM file\n");
        fclose(file);
        return NULL;
    }

    Image *img = malloc(sizeof(Image));
    fscanf(file, "%d %d\n255\n", &img->width, &img->height);
    img->data = malloc(sizeof(Pixel) * img->width * img->height);
    fread(img->data, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
    return img;
}

// Function to save a PPM image file
void save_ppm(const char *filename, const Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error saving file %s\n", filename);
        return;
    }

    fprintf(file, "P6\n%d %d\n255\n", img->width, img->height);
    fwrite(img->data, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

// Function to invert the colors of the image
void invert_image(Image *img) {
    for (int i = 0; i < img->width * img->height; i++) {
        img->data[i].r = 255 - img->data[i].r;
        img->data[i].g = 255 - img->data[i].g;
        img->data[i].b = 255 - img->data[i].b;
    }
}

// Function to adjust brightness of the image
void adjust_brightness(Image *img, int value) {
    for (int i = 0; i < img->width * img->height; i++) {
        img->data[i].r = (img->data[i].r + value > 255) ? 255 : (img->data[i].r + value < 0 ? 0 : img->data[i].r + value);
        img->data[i].g = (img->data[i].g + value > 255) ? 255 : (img->data[i].g + value < 0 ? 0 : img->data[i].g + value);
        img->data[i].b = (img->data[i].b + value > 255) ? 255 : (img->data[i].b + value < 0 ? 0 : img->data[i].b + value);
    }
}

// Function to convert the image to grayscale
void to_grayscale(Image *img) {
    for (int i = 0; i < img->width * img->height; i++) {
        unsigned char gray = (img->data[i].r + img->data[i].g + img->data[i].b) / 3;
        img->data[i].r = gray;
        img->data[i].g = gray;
        img->data[i].b = gray;
    }
}

// Function to free the image memory
void free_image(Image *img) {
    free(img->data);
    free(img);
}

// Main function demonstrating the image editing capabilities
int main(int argc, char *argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input.ppm> <output.ppm>\n", argv[0]);
        return 1;
    }

    Image *img = load_ppm(argv[1]);
    if (img == NULL) {
        fprintf(stderr, "Could not load image.\n");
        return 1;
    }

    int choice;
    printf("Image Editor Menu:\n");
    printf("1. Invert Image\n");
    printf("2. Adjust Brightness\n");
    printf("3. Convert to Grayscale\n");
    printf("Choose an option (1-3): ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            invert_image(img);
            printf("Image inverted.\n");
            break;
        case 2: {
            int brightness;
            printf("Enter brightness adjustment (-255 to 255): ");
            scanf("%d", &brightness);
            adjust_brightness(img, brightness);
            printf("Brightness adjusted by %d.\n", brightness);
            break;
        }
        case 3:
            to_grayscale(img);
            printf("Image converted to grayscale.\n");
            break;
        default:
            printf("Invalid choice!\n");
            free_image(img);
            return 1;
    }

    save_ppm(argv[2], img);
    printf("Processed image saved as %s.\n", argv[2]);
    free_image(img);
    return 0;
}