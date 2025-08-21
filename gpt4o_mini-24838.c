//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIM 1024
#define MAX_COLOR 255

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width, height;
    Pixel pixels[MAX_DIM][MAX_DIM];
} Image;

void read_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        perror("Unable to open file");
        exit(1);
    }

    char header[3];
    fscanf(file, "%s", header);
    fscanf(file, "%d %d", &img->width, &img->height);
    int max_color_value;
    fscanf(file, "%d", &max_color_value);
    fgetc(file); // Consume the newline character

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = fgetc(file);
            img->pixels[y][x].g = fgetc(file);
            img->pixels[y][x].b = fgetc(file);
        }
    }

    fclose(file);
}

void write_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        perror("Unable to open file");
        exit(1);
    }

    fprintf(file, "P6\n%d %d\n%d\n", img->width, img->height, MAX_COLOR);
    
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            fputc(img->pixels[y][x].r, file);
            fputc(img->pixels[y][x].g, file);
            fputc(img->pixels[y][x].b, file);
        }
    }

    fclose(file);
}

void flip_image_vertically(Image *img) {
    for (int y = 0; y < img->height / 2; y++) {
        for (int x = 0; x < img->width; x++) {
            Pixel temp = img->pixels[y][x];
            img->pixels[y][x] = img->pixels[img->height - 1 - y][x];
            img->pixels[img->height - 1 - y][x] = temp;
        }
    }
}

void change_brightness(Image *img, int delta) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = (img->pixels[y][x].r + delta < 0) ? 0 : 
                                   (img->pixels[y][x].r + delta > MAX_COLOR) ? MAX_COLOR : 
                                   img->pixels[y][x].r + delta;
                                   
            img->pixels[y][x].g = (img->pixels[y][x].g + delta < 0) ? 0 : 
                                   (img->pixels[y][x].g + delta > MAX_COLOR) ? MAX_COLOR : 
                                   img->pixels[y][x].g + delta;
                                   
            img->pixels[y][x].b = (img->pixels[y][x].b + delta < 0) ? 0 : 
                                   (img->pixels[y][x].b + delta > MAX_COLOR) ? MAX_COLOR : 
                                   img->pixels[y][x].b + delta;
        }
    }
}

void change_contrast(Image *img, float factor) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = (unsigned char)(fmax(0, fmin(MAX_COLOR, ((img->pixels[y][x].r - 128) * factor) + 128)));
            img->pixels[y][x].g = (unsigned char)(fmax(0, fmin(MAX_COLOR, ((img->pixels[y][x].g - 128) * factor) + 128)));
            img->pixels[y][x].b = (unsigned char)(fmax(0, fmin(MAX_COLOR, ((img->pixels[y][x].b - 128) * factor) + 128)));
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 6) {
        printf("Usage: %s <input_image.ppm> <output_image.ppm> <flip|brightness|contrast> <value>\n", argv[0]);
        return 1;
    }

    Image img;
    read_image(argv[1], &img);

    if (strcmp(argv[3], "flip") == 0) {
        flip_image_vertically(&img);
    } else if (strcmp(argv[3], "brightness") == 0) {
        int brightness_value = atoi(argv[4]);
        change_brightness(&img, brightness_value);
    } else if (strcmp(argv[3], "contrast") == 0) {
        float contrast_value = atof(argv[4]);
        change_contrast(&img, contrast_value);
    } else {
        printf("Invalid operation. Choose from 'flip', 'brightness', or 'contrast'.\n");
        return 1;
    }
    
    write_image(argv[2], &img);
    printf("Image processing complete. Output saved to %s\n", argv[2]);
    return 0;
}