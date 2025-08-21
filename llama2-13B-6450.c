//LLAMA2-13B DATASET v1.0 Category: Image Editor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/mman.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

#define WIDTH 640
#define HEIGHT 480
#define BUFFER_SIZE 4096

typedef struct {
    char *data;
    int width;
    int height;
} image_t;

image_t *load_image(const char *filename) {
    image_t *image = malloc(sizeof(image_t));
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        perror("Failed to open image file");
        return NULL;
    }
    struct stat stat_info;
    fstat(fd, &stat_info);
    image->width = stat_info.st_size / WIDTH * 3;
    image->height = stat_info.st_size / HEIGHT;
    image->data = malloc(image->width * image->height * 3);
    read(fd, image->data, image->width * image->height * 3);
    close(fd);
    return image;
}

void draw_shape(image_t *image, int x, int y, int color) {
    int i, j;
    for (i = x; i < x + 1; i++) {
        for (j = y; j < y + 1; j++) {
            image->data[(i * image->width * 3) + (j * 3)] = color;
        }
    }
}

void save_image(image_t *image, const char *filename) {
    int fd = open(filename, O_RDWR | O_CREAT, 0644);
    if (fd == -1) {
        perror("Failed to open image file");
        return;
    }
    write(fd, image->data, image->width * image->height * 3);
    close(fd);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }
    image_t *image = load_image(argv[1]);
    if (image == NULL) {
        return 1;
    }
    char key = 0;
    while (1) {
        clear();
        printf("Drawing on image...\n");
        for (int i = 0; i < image->width; i++) {
            for (int j = 0; j < image->height; j++) {
                draw_shape(image, i, j, (i + j) % 2 ? 0x000000 : 0xFFFFFF);
            }
        }
        printf("Press a key to save and exit, or 'q' to quit\n");
        key = getchar();
        if (key == 'q') {
            break;
        }
        if (key == 's') {
            save_image(image, "output.bmp");
        }
    }
    free(image->data);
    free(image);
    return 0;
}

void clear() {
    printf("\033[2J\033[H");
}