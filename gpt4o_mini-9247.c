//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 800
#define MAX_ITER 1000

void save_ppm(const char* filename, unsigned char* buffer) {
    FILE* f = fopen(filename, "wb");
    fprintf(f, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(buffer, 1, WIDTH * HEIGHT * 3, f);
    fclose(f);
}

void generate_mandelbrot(unsigned char* buffer) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 0.0;
            double zy = 0.0;
            double cx = (x - WIDTH / 2.0) * 4.0 / WIDTH;
            double cy = (y - HEIGHT / 2.0) * 4.0 / HEIGHT;
            int iter = 0;
            
            while (zx * zx + zy * zy < 4 && iter < MAX_ITER) {
                double temp_zx = zx * zx - zy * zy + cx;
                zy = 2.0 * zx * zy + cy;
                zx = temp_zx;
                iter++;
            }
            
            int color = iter == MAX_ITER ? 0 : (iter * 255 / MAX_ITER);
            buffer[(y * WIDTH + x) * 3 + 0] = color; // Red
            buffer[(y * WIDTH + x) * 3 + 1] = 0;     // Green
            buffer[(y * WIDTH + x) * 3 + 2] = color; // Blue
        }
    }
}

int main() {
    unsigned char* buffer = (unsigned char*)malloc(WIDTH * HEIGHT * 3);
    if (buffer == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    generate_mandelbrot(buffer);
    save_ppm("mandelbrot.ppm", buffer);
    
    free(buffer);
    printf("Mandelbrot set generated and saved to mandelbrot.ppm\n");
    return 0;
}