//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <stdint.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_THREADS 8

typedef struct {
    uint8_t (*input)[WIDTH];
    uint8_t (*output)[WIDTH];
    int start_row;
    int end_row;
    float kernel[3][3];
} ThreadData;

void *apply_gaussian_blur(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    uint8_t (*input)[WIDTH] = data->input;
    uint8_t (*output)[WIDTH] = data->output;
    
    for (int i = data->start_row; i < data->end_row; i++) {
        for (int j = 0; j < WIDTH; j++) {
            float sum = 0;
            float weight_sum = 0;

            for (int m = -1; m <= 1; m++) {
                for (int n = -1; n <= 1; n++) {
                    int x = j + n;
                    int y = i + m;

                    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
                        sum += input[y][x] * data->kernel[m + 1][n + 1];
                        weight_sum += data->kernel[m + 1][n + 1];
                    }
                }
            }
            output[i][j] = (uint8_t)(sum / weight_sum);
        }
    }
    return NULL;
}

void create_gaussian_kernel(float kernel[3][3]) {
    float sigma = 1.0f;
    float sum = 0.0f;

    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            kernel[x + 1][y + 1] = exp(-(x * x + y * y) / (2 * sigma * sigma)) / (2 * M_PI * sigma * sigma);
            sum += kernel[x + 1][y + 1];
        }
    }
    
    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 3; y++) {
            kernel[x][y] /= sum;
        }
    }
}

void read_image(const char *filename, uint8_t image[HEIGHT][WIDTH]) {
    FILE *file = fopen(filename, "rb");
    fseek(file, 54, SEEK_SET); // Skip header
    fread(image, sizeof(uint8_t), HEIGHT * WIDTH, file);
    fclose(file);
}

void write_image(const char *filename, uint8_t image[HEIGHT][WIDTH]) {
    FILE *file = fopen(filename, "wb");
    // BMP header (simplified for grayscale 8-bit images)
    uint8_t header[54] = {
        'B', 'M',  // BM
        0, 0, 0, 0, // Size (will fill later)
        0, 0, 0, 0, // Reserved
        54, 0, 0, 0, // Offset to pixel array
        40, 0, 0, 0, // Size of DIB header
        WIDTH & 0xFF, (WIDTH >> 8) & 0xFF, 
        (WIDTH >> 16) & 0xFF, (WIDTH >> 24) & 0xFF, // Width
        HEIGHT & 0xFF, (HEIGHT >> 8) & 0xFF,
        (HEIGHT >> 16) & 0xFF, (HEIGHT >> 24) & 0xFF, // Height
        1, 0, // Color planes
        8, 0, // Bits per pixel
        0, 0, 0, 0, // Compression
        HEIGHT * WIDTH, 0, 0, 0, // Image size (0 = no compression)
        0, 0, 0, 0, // Horizontal resolution
        0, 0, 0, 0, // Vertical resolution
        0, 0, 0, 0, // Colors in palette
        0, 0, 0, 0 // Important colors
    };
    
    // Filling the size of file
    uint32_t file_size = 54 + (HEIGHT * WIDTH);
    header[2] = (file_size & 0xFF);
    header[3] = ((file_size >> 8) & 0xFF);
    header[4] = ((file_size >> 16) & 0xFF);
    header[5] = ((file_size >> 24) & 0xFF);
    
    fwrite(header, sizeof(uint8_t), 54, file);
    fwrite(image, sizeof(uint8_t), HEIGHT * WIDTH, file);
    fclose(file);
}

int main() {
    uint8_t input_image[HEIGHT][WIDTH];
    uint8_t output_image[HEIGHT][WIDTH];
    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];
    float kernel[3][3];
    create_gaussian_kernel(kernel);

    read_image("input.bmp", input_image);

    int rows_per_thread = HEIGHT / MAX_THREADS;
    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].input = input_image;
        thread_data[i].output = output_image;
        thread_data[i].start_row = i * rows_per_thread;
        thread_data[i].end_row = (i == MAX_THREADS - 1) ? HEIGHT : thread_data[i].start_row + rows_per_thread;
        for (int x = 0; x < 3; x++) {
            for (int y = 0; y < 3; y++) {
                thread_data[i].kernel[x][y] = kernel[x][y];
            }
        }
        pthread_create(&threads[i], NULL, apply_gaussian_blur, &thread_data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    write_image("output.bmp", output_image);
    printf("Gaussian blur applied! Check output.bmp for results!\n");

    return 0;
}