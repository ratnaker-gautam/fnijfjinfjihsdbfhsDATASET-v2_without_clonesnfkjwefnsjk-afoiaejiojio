//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width, height;
    Pixel *pixels;
} Image;

Image* load_image(const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return NULL;
    }

    char header[54];
    if (fread(header, 1, 54, file) != 54) {
        fprintf(stderr, "Error: could not read header from file %s\n", filename);
        fclose(file);
        return NULL;
    }

    if (header[0] != 'B' || header[1] != 'M') {
        fprintf(stderr, "Error: file %s is not a valid BMP file\n", filename);
        fclose(file);
        return NULL;
    }

    int width = *(int*)(header + 18);
    int height = *(int*)(header + 22);
    int bits_per_pixel = *(int*)(header + 28);
    if (bits_per_pixel != 24) {
        fprintf(stderr, "Error: file %s is not a 24-bit BMP file\n", filename);
        fclose(file);
        return NULL;
    }

    int padding = (4 - (width * 3) % 4) % 4;

    Image* image = (Image*)malloc(sizeof(Image));
    image->width = width;
    image->height = height;
    image->pixels = (Pixel*)malloc(width * height * sizeof(Pixel));

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            Pixel pixel;
            fread(&pixel, 1, 3, file);
            image->pixels[y * width + x] = pixel;
        }
        fseek(file, padding, SEEK_CUR);
    }

    fclose(file);
    return image;
}

void save_image(const Image* image, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", filename);
        return;
    }

    char header[54];
    memcpy(header, "BM", 2);
    *(int*)(header + 2) = 54 + image->width * image->height * 3;
    *(int*)(header + 10) = 54;
    *(int*)(header + 14) = 40;
    *(int*)(header + 18) = image->width;
    *(int*)(header + 22) = image->height;
    *(short*)(header + 26) = 1;
    *(short*)(header + 28) = 24;
    *(int*)(header + 30) = 0;
    *(int*)(header + 34) = 0;
    *(int*)(header + 38) = 0;
    *(int*)(header + 42) = 0;
    *(int*)(header + 46) = 0;
    *(int*)(header + 50) = 0;

    fwrite(header, 1, 54, file);

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel pixel = image->pixels[y * image->width + x];
            fwrite(&pixel, 1, 3, file);
        }
        for (int i = 0; i < image->width * 3 % 4; i++) {
            fputc(0, file);
        }
    }

    fclose(file);
}

void hide_message(Image* image, const char *message) {
    int message_length = strlen(message);
    if (message_length * 8 > image->width * image->height * 3) {
        fprintf(stderr, "Error: message is too long to hide in image\n");
        return;
    }

    int bit_index = 0;
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel pixel = image->pixels[y * image->width + x];
            for (int i = 0; i < 3; i++) {
                int bit = (message[bit_index / 8] >> (7 - bit_index % 8)) & 1;
                pixel.b &= ~1;
                pixel.b |= bit;
                bit_index++;
                if (bit_index == message_length * 8) {
                    return;
                }
            }
            image->pixels[y * image->width + x] = pixel;
        }
    }
}

char* extract_message(const Image* image) {
    int message_length = 0;
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            Pixel pixel = image->pixels[y * image->width + x];
            for (int i = 0; i < 3; i++) {
                int bit = pixel.b & 1;
                message_length |= bit << (7 - message_length % 8);
                message_length++;
                if (message_length % 8 == 0) {
                    return (char*)malloc(message_length / 8 + 1);
                }
            }
        }
    }
    return NULL;
}

int main(int argc, char** argv) {
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <input image> <output image> <message> <hide/extract>\n", argv[0]);
        return 1;
    }

    Image* image = load_image(argv[1]);
    if (!image) {
        return 1;
    }

    if (strcmp(argv[4], "hide") == 0) {
        hide_message(image, argv[3]);
    } else if (strcmp(argv[4], "extract") == 0) {
        char* message = extract_message(image);
        if (!message) {
            fprintf(stderr, "Error: no message found in image\n");
            return 1;
        }
        printf("Message: %s\n", message);
        free(message);
    } else {
        fprintf(stderr, "Error: invalid operation %s\n", argv[4]);
        return 1;
    }

    save_image(image, argv[2]);

    free(image->pixels);
    free(image);

    return 0;
}