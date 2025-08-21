//GPT-4o-mini DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_COLOR_VALUE 255

typedef struct {
    uint8_t r, g, b; // RGB color
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

void load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(1);
    }
    
    fseek(file, 54, SEEK_SET); // Skip the BMP header
    fread(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void save_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Could not open file %s for writing.\n", filename);
        exit(1);
    }
    
    // Write BMP header
    uint8_t header[54] = {
        0x42, 0x4D,         // BM
        0, 0, 0, 0,        // Size of the BMP file
        0, 0,               // Reserved 1
        0, 0,               // Reserved 2
        54, 0, 0, 0,       // Offset to start of pixel array
        40, 0, 0, 0,       // DIB header size
        WIDTH, 0, 0, 0,    // Width
        HEIGHT, 0, 0, 0,   // Height
        1, 0,               // Number of color planes
        24, 0,              // Bits per pixel
        0, 0, 0, 0,        // Compression (none)
        WIDTH * HEIGHT * 3, // Size of raw bitmap data
        0x13, 0x0B, 0, 0,  // Pixels per meter (2835)
        0x13, 0x0B, 0, 0,  // Pixels per meter (2835)
        0, 0, 0, 0,        // Number of colors in palette
        0, 0, 0, 0         // Important color count
    };

    // Set the size of the file
    uint32_t file_size = sizeof(header) + WIDTH * HEIGHT * sizeof(Pixel);
    header[2] = (uint8_t)(file_size);
    header[3] = (uint8_t)(file_size >> 8);
    header[4] = (uint8_t)(file_size >> 16);
    header[5] = (uint8_t)(file_size >> 24);

    fwrite(header, sizeof(uint8_t), 54, file);
    fwrite(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
}

void flip_image(Image *img) {
    Image temp;
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            temp.pixels[y][x] = img->pixels[y][WIDTH - 1 - x]; // Flip horizontally
        }
    }
    memcpy(img->pixels, temp.pixels, sizeof(temp.pixels));
}

void change_brightness(Image *img, int value) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (img->pixels[y][x].r + value > MAX_COLOR_VALUE) ? MAX_COLOR_VALUE :
                                   (img->pixels[y][x].r + value < 0) ? 0 :
                                   img->pixels[y][x].r + value;
            img->pixels[y][x].g = (img->pixels[y][x].g + value > MAX_COLOR_VALUE) ? MAX_COLOR_VALUE :
                                   (img->pixels[y][x].g + value < 0) ? 0 :
                                   img->pixels[y][x].g + value;
            img->pixels[y][x].b = (img->pixels[y][x].b + value > MAX_COLOR_VALUE) ? MAX_COLOR_VALUE :
                                   (img->pixels[y][x].b + value < 0) ? 0 :
                                   img->pixels[y][x].b + value;
        }
    }
}

void apply_contrast(Image *img, float factor) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            img->pixels[y][x].r = (int)(factor * (img->pixels[y][x].r - 128) + 128);
            img->pixels[y][x].g = (int)(factor * (img->pixels[y][x].g - 128) + 128);
            img->pixels[y][x].b = (int)(factor * (img->pixels[y][x].b - 128) + 128);
            
            img->pixels[y][x].r = img->pixels[y][x].r < 0 ? 0 : (img->pixels[y][x].r > MAX_COLOR_VALUE ? MAX_COLOR_VALUE : img->pixels[y][x].r);
            img->pixels[y][x].g = img->pixels[y][x].g < 0 ? 0 : (img->pixels[y][x].g > MAX_COLOR_VALUE ? MAX_COLOR_VALUE : img->pixels[y][x].g);
            img->pixels[y][x].b = img->pixels[y][x].b < 0 ? 0 : (img->pixels[y][x].b > MAX_COLOR_VALUE ? MAX_COLOR_VALUE : img->pixels[y][x].b);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 5) {
        fprintf(stderr, "Usage: %s <input.bmp> <output.bmp> <brightness> <contrast>\n", argv[0]);
        return 1;
    }

    Image img;
    load_image(argv[1], &img);

    int brightness = atoi(argv[3]);
    float contrast = atof(argv[4]);

    change_brightness(&img, brightness);
    apply_contrast(&img, contrast);
    flip_image(&img);

    save_image(argv[2], &img);

    printf("Image processing complete! Output saved to %s\n", argv[2]);
    return 0;
}