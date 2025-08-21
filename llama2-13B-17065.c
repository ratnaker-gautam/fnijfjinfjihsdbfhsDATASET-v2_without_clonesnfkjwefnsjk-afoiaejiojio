//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>
#include <utime.h>

#define WIDTH 640
#define HEIGHT 480
#define BPP 32
#define BUFFER_SIZE (WIDTH * HEIGHT * BPP / 8)

typedef struct {
    char *data;
    int width;
    int height;
    int bpp;
} image_t;

image_t *load_image(const char *filename) {
    image_t *image = malloc(sizeof(image_t));
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Error opening file");
        return NULL;
    }

    struct stat stats;
    if (fstat(fd, &stats) == -1) {
        perror("Error statting file");
        close(fd);
        return NULL;
    }

    image->width = stats.st_size / (WIDTH * BPP / 8);
    image->height = stats.st_size % (WIDTH * BPP / 8) / BPP;
    image->bpp = BPP;

    char *data = mmap(NULL, BUFFER_SIZE, PROT_READ, MAP_FILE | MAP_PRIVATE, fd, 0);
    if (data == MAP_FAILED) {
        perror("Error mmapping file");
        close(fd);
        return NULL;
    }

    image->data = data;
    close(fd);

    return image;
}

void save_image(const char *filename, image_t *image) {
    int fd = open(filename, O_CREAT | O_TRUNC | O_WRONLY, 0644);
    if (fd == -1) {
        perror("Error creating file");
        return;
    }

    char *data = image->data;
    write(fd, data, BUFFER_SIZE);
    close(fd);
}

void draw_line(image_t *image, int x1, int y1, int x2, int y2) {
    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);
    int stepx = x2 < x1 ? -1 : 1;
    int stepy = y2 < y1 ? -1 : 1;
    int x = x1;
    int y = y1;

    for (int i = 0; i < dx; i++) {
        put_pixel(image, x, y);
        x += stepx;
    }

    for (int i = 0; i < dy; i++) {
        put_pixel(image, x, y);
        y += stepy;
    }
}

void put_pixel(image_t *image, int x, int y) {
    if (x < 0 || x >= image->width || y < 0 || y >= image->height) {
        return;
    }

    int index = (y * image->width * BPP) + (x * BPP);
    image->data[index] = (image->data[index] & 0x00ffffff) | (0x00000001 << (BPP - 1));
}

void main() {
    image_t *image = load_image("image.bmp");
    if (image == NULL) {
        return;
    }

    int width = image->width;
    int height = image->height;
    int bpp = image->bpp;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            draw_line(image, x, y, x + 10, y);
        }
    }

    save_image("output.bmp", image);
}