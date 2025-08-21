//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel data[MAX_HEIGHT][MAX_WIDTH];
} Image;

Image load_bmp(const char *filename);
void save_bmp(const char *filename, Image img);
void invert_colors(Image *img);
void grayscale(Image *img);
void display_image_info(Image img);

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_bmp> <output_bmp> [invert|grayscale]\n", argv[0]);
        return 1;
    }

    Image img = load_bmp(argv[1]);
    if (img.data[0][0].r == 0 && img.data[0][0].g == 0 && img.data[0][0].b == 0) {
        printf("Failed to load image.\n");
        return 1;
    }

    display_image_info(img);

    if (argc == 4) {
        if (strcmp(argv[3], "invert") == 0) {
            invert_colors(&img);
            printf("Inverted colors of the image.\n");
        } else if (strcmp(argv[3], "grayscale") == 0) {
            grayscale(&img);
            printf("Converted image to grayscale.\n");
        } else {
            printf("Unknown operation. Use 'invert' or 'grayscale'.\n");
            return 1;
        }
    }

    save_bmp(argv[2], img);
    printf("Image saved to %s\n", argv[2]);
    return 0;
}

Image load_bmp(const char *filename) {
    FILE *f = fopen(filename, "rb");
    Image img;
    img.width = 0;
    img.height = 0;

    if (!f) {
        return img;
    }

    fseek(f, 18, SEEK_SET);
    fread(&img.width, 4, 1, f);
    fread(&img.height, 4, 1, f);

    fseek(f, 54, SEEK_SET); // Move to pixel data
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            fread(&img.data[y][x], sizeof(Pixel), 1, f);
        }
    }

    fclose(f);
    return img;
}

void save_bmp(const char *filename, Image img) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        return;
    }

    // BMP file header
    uint16_t bfType = 0x4D42;  // "BM"
    uint32_t bfSize = 54 + 3 * img.width * img.height;
    uint16_t bfReserved1 = 0;
    uint16_t bfReserved2 = 0;
    uint32_t bfOffBits = 54;

    fwrite(&bfType, sizeof(uint16_t), 1, f);
    fwrite(&bfSize, sizeof(uint32_t), 1, f);
    fwrite(&bfReserved1, sizeof(uint16_t), 1, f);
    fwrite(&bfReserved2, sizeof(uint16_t), 1, f);
    fwrite(&bfOffBits, sizeof(uint32_t), 1, f);

    // BMP info header
    uint32_t biSize = 40;
    uint32_t biWidth = img.width;
    uint32_t biHeight = img.height;
    uint16_t biPlanes = 1;
    uint16_t biBitCount = 24; // 24 bits per pixel
    uint32_t biCompression = 0;
    uint32_t biSizeImage = 0;
    uint32_t biXPelsPerMeter = 0;
    uint32_t biYPelsPerMeter = 0;
    uint32_t biClrUsed = 0;
    uint32_t biClrImportant = 0;

    fwrite(&biSize, sizeof(uint32_t), 1, f);
    fwrite(&biWidth, sizeof(uint32_t), 1, f);
    fwrite(&biHeight, sizeof(uint32_t), 1, f);
    fwrite(&biPlanes, sizeof(uint16_t), 1, f);
    fwrite(&biBitCount, sizeof(uint16_t), 1, f);
    fwrite(&biCompression, sizeof(uint32_t), 1, f);
    fwrite(&biSizeImage, sizeof(uint32_t), 1, f);
    fwrite(&biXPelsPerMeter, sizeof(uint32_t), 1, f);
    fwrite(&biYPelsPerMeter, sizeof(uint32_t), 1, f);
    fwrite(&biClrUsed, sizeof(uint32_t), 1, f);
    fwrite(&biClrImportant, sizeof(uint32_t), 1, f);

    // Writing the pixel data
    fseek(f, 54, SEEK_SET);
    for (int y = 0; y < img.height; y++) {
        for (int x = 0; x < img.width; x++) {
            fwrite(&img.data[y][x], sizeof(Pixel), 1, f);
        }
    }

    fclose(f);
}

void invert_colors(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->data[y][x].r = 255 - img->data[y][x].r;
            img->data[y][x].g = 255 - img->data[y][x].g;
            img->data[y][x].b = 255 - img->data[y][x].b;
        }
    }
}

void grayscale(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            uint8_t gray = (img->data[y][x].r + img->data[y][x].g + img->data[y][x].b) / 3;
            img->data[y][x].r = gray;
            img->data[y][x].g = gray;
            img->data[y][x].b = gray;
        }
    }
}

void display_image_info(Image img) {
    printf("Image Width: %d\n", img.width);
    printf("Image Height: %d\n", img.height);
}