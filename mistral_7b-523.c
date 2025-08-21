//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 32
#define BMP_SIZE (WIDTH * HEIGHT * 3)

typedef struct {
    char identifier[2];
    unsigned short file_size;
    short reserved1, reserved2;
    unsigned short offset_data;
    unsigned short dib_header_size;
    unsigned short width, height;
    short planes, bit_count;
    unsigned short compression, size_image;
    unsigned short x_pixels_per_meter, y_pixels_per_meter;
    unsigned char colors_used[1];
    unsigned char important_colors[1];
} BITMAP_FILE_HEADER;

typedef struct {
    unsigned short type;
    unsigned short size;
} IMAGE_DATA_HEADER;

void read_bmp_file(char *filename, unsigned char **data) {
    FILE *fp;
    BITMAP_FILE_HEADER file_header;
    IMAGE_DATA_HEADER image_data_header;
    char buffer[BMP_SIZE + sizeof(BITMAP_FILE_HEADER) + sizeof(IMAGE_DATA_HEADER)];

    fp = fopen(filename, "rb");
    fread(&file_header, sizeof(BITMAP_FILE_HEADER), 1, fp);
    fread(&image_data_header, sizeof(IMAGE_DATA_HEADER), 1, fp);

    if (file_header.file_size != (file_header.dib_header_size + image_data_header.size)) {
        printf("Invalid BMP file.\n");
        exit(EXIT_FAILURE);
    }

    *data = malloc(image_data_header.size);
    fread(*data, image_data_header.size, 1, fp);
    fclose(fp);
}

void bmp_to_ascii(unsigned char *data) {
    int i, j, pixel, intensity;
    char ascii_art[HEIGHT][WIDTH];

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            pixel = (i * WIDTH + j) * 3;
            intensity = data[pixel] + data[pixel + 1] + data[pixel + 2];
            intensity /= 3;

            if (intensity > 128) {
                ascii_art[i][j] = '█';
            } else {
                ascii_art[i][j] = '░';
            }
        }
    }

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH - 1; j++) {
            printf("%c", ascii_art[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <BMP file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    unsigned char *bmp_data;

    read_bmp_file(argv[1], &bmp_data);
    bmp_to_ascii(bmp_data);
    free(bmp_data);

    return EXIT_SUCCESS;
}

/*
__________
|   ____  |
|  /  __\\|
| /  /__/ |
|/_______/|
|  |  |  |
|  |  |__|
|__|_________
*/