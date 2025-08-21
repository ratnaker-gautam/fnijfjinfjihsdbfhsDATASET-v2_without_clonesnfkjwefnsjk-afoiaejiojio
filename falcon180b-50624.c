//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 100
#define HEIGHT 50

char image[HEIGHT][WIDTH];

void load_image(char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error loading image %s\n", filename);
        exit(1);
    }

    fseek(file, 54, SEEK_SET); // skip header
    int size = 0;
    fread(&size, sizeof(int), 1, file);

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int value = fgetc(file);
            if (value < 128) {
                image[y][x] = '@';
            } else {
                image[y][x] = '.';
            }
        }
    }

    fclose(file);
}

void print_image() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", image[y][x]);
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        printf("Usage: %s input.bmp output.txt\n", argv[0]);
        return 1;
    }

    load_image(argv[1]);
    print_image();

    FILE* output = fopen(argv[2], "w");
    if (!output) {
        printf("Error creating output file %s\n", argv[2]);
        return 1;
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(output, "%c", image[y][x]);
        }
        fprintf(output, "\n");
    }

    fclose(output);

    return 0;
}