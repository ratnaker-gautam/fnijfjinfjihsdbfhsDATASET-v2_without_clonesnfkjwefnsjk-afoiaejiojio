//MISTRAL-7B DATASET v1.0 Category: Image Editor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <math.h>
#include <time.h>

#define IMAGE_SIZE 3 * 320 * 240
#define BUFFER_SIZE IMAGE_SIZE * 3
#define CHANNELS 3

typedef struct {
    int x, y;
    double r, g, b;
} Pixel;

void observe(Pixel* img, int width, int height) {
    int x, y;
    double avg_r = 0, avg_g = 0, avg_b = 0;
    double total_r = 0, total_g = 0, total_b = 0;
    double r_var = 0, g_var = 0, b_var = 0;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            Pixel p = img[y * width + x];
            avg_r += p.r;
            avg_g += p.g;
            avg_b += p.b;

            total_r += pow(p.r, 2);
            total_g += pow(p.g, 2);
            total_b += pow(p.b, 2);

            r_var += pow(p.r, 2) * (p.r - avg_r);
            g_var += pow(p.g, 2) * (p.g - avg_g);
            b_var += pow(p.b, 2) * (p.b - avg_b);
        }
    }

    double stddev_r = sqrt(r_var / (width * height));
    double stddev_g = sqrt(g_var / (width * height));
    double stddev_b = sqrt(b_var / (width * height));

    printf("Average R: %.2f, G: %.2f, B: %.2f\n", avg_r / (width * height), avg_g / (width * height), avg_b / (width * height));
    printf("Standard deviation R: %.2f, G: %.2f, B: %.2f\n", stddev_r, stddev_g, stddev_b);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        perror("Failed to open file");
        return 1;
    }

    void* img_ptr = mmap(NULL, BUFFER_SIZE, PROT_READ, MAP_PRIVATE, fd, 0);
    if (img_ptr == MAP_FAILED) {
        perror("Failed to map file to memory");
        close(fd);
        return 1;
    }

    close(fd);

    Pixel* img = (Pixel*) img_ptr;
    observe(img, 320, 240);

    munmap(img_ptr, BUFFER_SIZE);

    return 0;
}