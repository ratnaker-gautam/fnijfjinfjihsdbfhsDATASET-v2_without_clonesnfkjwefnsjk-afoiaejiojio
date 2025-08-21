//MISTRAL-7B DATASET v1.0 Category: Pixel Art Generator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#define WIDTH 32
#define HEIGHT 32
#define BPP 3
typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Pixel;
Pixel pix[WIDTH][HEIGHT];
void generateArt() {
    int x, y;
    for (x = 0; x < WIDTH; x++) {
        for (y = 0; y < HEIGHT; y++) {
            pix[x][y].r = rand() % 256;
            pix[x][y].g = rand() % 256;
            pix[x][y].b = rand() % 256;
            if ((x % 2 == 0 && y % 2 == 0) || (x % 2 != 0 && y % 2 != 0)) {
                pix[x][y].r = 255;
                pix[x][y].g = 0;
                pix[x][y].b = 0;
            }
        }
    }
}
void saveArt(const char *filename) {
    int fd, x, y;
    char buffer[3 * WIDTH];
    fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            sprintf(buffer, "%02x%02x%02x", pix[x][y].b, pix[x][y].g, pix[x][y].r);
            write(fd, buffer, 3);
        }
    }
    close(fd);
}
int main() {
    srand(time(NULL));
    generateArt();
    saveArt("art.bmp");
    return 0;
}