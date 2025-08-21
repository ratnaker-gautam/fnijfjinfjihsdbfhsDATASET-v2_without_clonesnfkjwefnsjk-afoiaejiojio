//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <sys/stat.h>

#define WIDTH 64
#define HEIGHT 64
#define BPP 3
#define SIZE (WIDTH * HEIGHT * BPP / 8)

typedef struct {
    char magic[2];
    unsigned int width;
    unsigned int height;
    unsigned int bpp;
    unsigned char *pixels;
} bmp_header;

void write_bmp_file(const char *filename, const unsigned char *pixels) {
    bmp_header header = {
        .magic = {'B', 'M'},
        .width = WIDTH,
        .height = HEIGHT,
        .bpp = BPP,
    };

    int file = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    if (file < 0) {
        perror("open");
        exit(EXIT_FAILURE);
    }

    write(file, &header, sizeof(header));
    mmap(NULL, SIZE, PROT_WRITE, MAP_PRIVATE, file, 0);
    memcpy(mmap(NULL, SIZE, PROT_WRITE, MAP_PRIVATE, file, 0), pixels, SIZE);
    munmap(NULL, SIZE);
    close(file);
}

void generate_pixel_art(unsigned char *pixels) {
    int x, y;

    for (y = 0; y < HEIGHT; ++y) {
        for (x = 0; x < WIDTH; ++x) {
            if ((x & 1) && (y & 1)) {
                pixels[y * WIDTH * BPP / 8 + x * BPP / 8] = 0xFF;
            } else {
                pixels[y * WIDTH * BPP / 8 + x * BPP / 8] = 0x00;
            }
        }
    }
}

int main() {
    unsigned char *pixels = calloc(SIZE, sizeof(unsigned char));

    if (!pixels) {
        perror("calloc");
        exit(EXIT_FAILURE);
    }

    generate_pixel_art(pixels);
    write_bmp_file("output.bmp", pixels);

    free(pixels);

    return EXIT_SUCCESS;
}