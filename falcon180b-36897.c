//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define CHAR_SET ".,:;i1tf\"'!@#$%^&*()-_+=<>?/\\|}{[}]"

void draw_image(char image[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", image[y][x]);
        }
        printf("\n");
    }
}

void image_to_ascii(char image[HEIGHT][WIDTH], char ascii[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int brightness = (int) image[y][x] / 8;
            ascii[y][x] = CHAR_SET[brightness % strlen(CHAR_SET)];
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input_image.bmp output_ascii.txt\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    fseek(input_file, 0, SEEK_END);
    long file_size = ftell(input_file);
    fseek(input_file, 0, SEEK_SET);

    char image[HEIGHT][WIDTH];
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fread(&image[y][x], 1, 1, input_file);
        }
    }

    fclose(input_file);

    char ascii[HEIGHT][WIDTH];
    image_to_ascii(image, ascii);

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            fprintf(output_file, "%c", ascii[y][x]);
        }
        fprintf(output_file, "\n");
    }

    fclose(output_file);

    printf("Conversion complete!\n");

    return 0;
}