//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25

char image[HEIGHT][WIDTH];
char ascii_art[HEIGHT * WIDTH];

void load_image(char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        exit(1);
    }

    int count = 0;
    while (fgetc(fp)!= EOF) {
        image[count / WIDTH][count % WIDTH] = fgetc(fp);
        count++;
    }

    fclose(fp);
}

void convert_to_ascii() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            ascii_art[i * WIDTH + j] = (image[i][j] / 16) + 33;
        }
    }
}

void print_ascii_art() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", ascii_art[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_image output_ascii_art\n", argv[0]);
        exit(1);
    }

    load_image(argv[1]);
    convert_to_ascii();
    print_ascii_art();

    char* output_filename = argv[2];
    FILE* fp = fopen(output_filename, "w");
    if (fp == NULL) {
        printf("Error: Cannot create file %s\n", output_filename);
        exit(1);
    }

    for (int i = 0; i < HEIGHT * WIDTH; i++) {
        fprintf(fp, "%c", ascii_art[i]);
    }

    fclose(fp);
    printf("ASCII art saved to %s\n", output_filename);

    return 0;
}