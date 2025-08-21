//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

typedef struct {
    unsigned char r, g, b;
} Color;

Color getColor(int iter) {
    Color c;
    if (iter == MAX_ITER) {
        c.r = 0; c.g = 0; c.b = 0;
    } else {
        c.r = (iter * 9) % 256;
        c.g = (iter * 7) % 256;
        c.b = (iter * 5) % 256;
    }
    return c;
}

void saveBMP(const char *filename, unsigned char *data) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        perror("File opening failed");
        return;
    }

    unsigned char bmpFileHeader[14] = {
        'B', 'M', 0, 0, 0, 0, 0, 0, 0, 0, 40, 0, 0, 0
    };
    unsigned char bmpInfoHeader[40] = {
        40, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 24, 0
    };

    int fileSize = 14 + 40 + (WIDTH * HEIGHT * 3);
    bmpFileHeader[2] = (unsigned char)(fileSize);
    bmpFileHeader[3] = (unsigned char)(fileSize >> 8);
    bmpFileHeader[4] = (unsigned char)(fileSize >> 16);
    bmpFileHeader[5] = (unsigned char)(fileSize >> 24);

    bmpInfoHeader[18] = (unsigned char)(WIDTH);
    bmpInfoHeader[19] = (unsigned char)(WIDTH >> 8);
    bmpInfoHeader[20] = (unsigned char)(WIDTH >> 16);
    bmpInfoHeader[21] = (unsigned char)(WIDTH >> 24);
    bmpInfoHeader[22] = (unsigned char)(HEIGHT);
    bmpInfoHeader[23] = (unsigned char)(HEIGHT >> 8);
    bmpInfoHeader[24] = (unsigned char)(HEIGHT >> 16);
    bmpInfoHeader[25] = (unsigned char)(HEIGHT >> 24);

    fwrite(bmpFileHeader, sizeof(bmpFileHeader), 1, f);
    fwrite(bmpInfoHeader, sizeof(bmpInfoHeader), 1, f);
    fwrite(data, 3, WIDTH * HEIGHT, f);

    fclose(f);
}

void generateMandelbrot(unsigned char *image) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 0, zy = 0;
            double cX = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double cY = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int iter;

            for (iter = 0; iter < MAX_ITER; iter++) {
                double xTemp = zx * zx - zy * zy + cX;
                zy = 2.0 * zx * zy + cY;
                zx = xTemp;

                if ((zx * zx + zy * zy) > 4.0) break;
            }
            
            Color color = getColor(iter);
            image[(y * WIDTH + x) * 3 + 0] = color.b; // Blue
            image[(y * WIDTH + x) * 3 + 1] = color.g; // Green
            image[(y * WIDTH + x) * 3 + 2] = color.r; // Red
        }
    }
}

int main() {
    unsigned char *image = (unsigned char *)malloc(WIDTH * HEIGHT * 3);
    if (image == NULL) {
        perror("Unable to allocate memory for image");
        return 1;
    }

    generateMandelbrot(image);
    saveBMP("mandelbrot.bmp", image);

    free(image);
    printf("Mandelbrot fractal generated: mandelbrot.bmp\n");
    return 0;
}