//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <fcntl.h>

#define WIDTH 640
#define HEIGHT 480
#define BPP 32

typedef struct {
    uint32_t pixel[WIDTH * HEIGHT];
} image_t;

image_t *load_image(const char *filename) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open file");
        return NULL;
    }

    struct stat stat_info;
    if (fstat(fd, &stat_info) == -1) {
        perror("Failed to stat file");
        close(fd);
        return NULL;
    }

    image_t *image = malloc(sizeof(image_t));
    if (image == NULL) {
        perror("Failed to allocate memory");
        close(fd);
        return NULL;
    }

    uint32_t *ptr = image->pixel;
    size_t size = WIDTH * HEIGHT * sizeof(uint32_t);
    if (read(fd, ptr, size) != size) {
        perror("Failed to read file");
        free(image);
        close(fd);
        return NULL;
    }

    close(fd);
    return image;
}

void save_image(const char *filename, image_t *image) {
    int fd = open(filename, O_WRONLY | O_CREAT, 0644);
    if (fd == -1) {
        perror("Failed to open file");
        return;
    }

    uint32_t *ptr = image->pixel;
    size_t size = WIDTH * HEIGHT * sizeof(uint32_t);
    if (write(fd, ptr, size) != size) {
        perror("Failed to write file");
        close(fd);
        return;
    }

    close(fd);
}

void draw_line(image_t *image, int x1, int y1, int x2, int y2) {
    uint32_t *ptr = image->pixel;
    for (int i = 0; i < WIDTH; i++) {
        if (x1 == x2) {
            *ptr++ = 0x000000ff; // blue
        } else {
            *ptr++ = 0x0000ffff; // green
        }
        y1++;
        if (y1 == HEIGHT) {
            y1 = 0;
            x1++;
        }
    }
}

void draw_rectangle(image_t *image, int x, int y, int width, int height) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            draw_line(image, x + i, y + j, x + i + 1, y + j + 1);
        }
    }
}

int main(void) {
    image_t *image = load_image("image.bmp");
    if (image == NULL) {
        perror("Failed to load image");
        return 1;
    }

    draw_rectangle(image, 100, 100, 200, 100);
    draw_rectangle(image, 300, 100, 100, 200);

    save_image("output.bmp", image);

    free(image);
    return 0;
}