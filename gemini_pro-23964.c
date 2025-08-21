//GEMINI-pro DATASET v1.0 Category: Pixel Art Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_VALUE 255

unsigned char image[WIDTH][HEIGHT];

void generate_image() {
    int i, j;

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            image[i][j] = rand() % MAX_VALUE;
        }
    }
}

void write_image_to_file(char *filename) {
    int i, j;
    FILE *fp;

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file for writing");
        exit(EXIT_FAILURE);
    }

    fprintf(fp, "P2\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_VALUE);

    for (i = 0; i < WIDTH; i++) {
        for (j = 0; j < HEIGHT; j++) {
            fprintf(fp, "%d ", image[i][j]);
        }
        fprintf(fp, "\n");
    }

    fclose(fp);
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    generate_image();

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <output file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    write_image_to_file(argv[1]);

    return EXIT_SUCCESS;
}