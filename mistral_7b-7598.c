//MISTRAL-7B DATASET v1.0 Category: Image to ASCII art converter ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>

#define WIDTH 51
#define HEIGHT 15
#define MAX_CHAR 127
#define BUFFER_SIZE 1024
#define BMP_SIZE(width, height) ((width * 3 * height + 3) & ~3)

typedef struct {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
} RGB;

RGB read_pixel(FILE *fp, int x, int y) {
    RGB pixel;
    fseek(fp, (y - 1) * BMP_SIZE(WIDTH, HEIGHT) + 3 * (3 * (WIDTH * (y - 1) + x) + 2), SEEK_SET);
    fread(&pixel, sizeof(RGB), 1, fp);
    return pixel;
}

void write_pixel(FILE *fp, int x, int y, RGB color) {
    fseek(fp, (y - 1) * BMP_SIZE(WIDTH, HEIGHT) + 3 * (3 * (WIDTH * (y - 1) + x) + 2), SEEK_SET);
    fwrite(&color, sizeof(RGB), 1, fp);
}

void convert_image_to_ascii(FILE *input_file, FILE *output_file) {
    int i, j, intensity;
    char ascii_char[WIDTH];
    char ascii_art[HEIGHT][BUFFER_SIZE];
    char *ascii_art_ptr;
    RGB pixel;

    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            pixel = read_pixel(input_file, j, i);
            intensity = (pixel.red + pixel.green + pixel.blue) / 3;

            if (intensity > 127) {
                ascii_char[j] = ' ';
                for (char c = '~'; c > ' '; c--) {
                    if (intensity > rand() % 256) {
                        ascii_char[j] = c;
                        break;
                    }
                }
            } else {
                ascii_char[j] = '*';
                for (char c = ' '; c <= '~'; c++) {
                    if (intensity > rand() % 256) {
                        ascii_char[j] = c;
                        break;
                    }
                }
            }
        }

        ascii_art_ptr = ascii_art[i];
        strcpy(ascii_art_ptr, ascii_char);
        strcat(ascii_art_ptr, "\n");
    }

    for (i = 0; i < HEIGHT; i++) {
        fwrite(ascii_art[i], strlen(ascii_art[i]), 1, output_file);
    }
}

int main(int argc, char *argv[]) {
    FILE *input_file, *output_file;
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input_bmp_file> <output_ascii_file>\n", argv[0]);
        return 1;
    }

    srand(time(NULL));

    input_file = fopen(argv[1], "rb");
    if (input_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    convert_image_to_ascii(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    printf("The Enigma of Pixelated Whispers has been unlocked!\n");

    return 0;
}