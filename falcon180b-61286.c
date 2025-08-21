//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100

typedef struct {
    int width;
    int height;
    char data[MAX_WIDTH][MAX_HEIGHT];
} Image;

void print_image(Image *image) {
    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            printf("%c", image->data[y][x]);
        }
        printf("\n");
    }
}

void read_image(Image *image, FILE *fp) {
    fread(&image->width, sizeof(int), 1, fp);
    fread(&image->height, sizeof(int), 1, fp);

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            fread(&image->data[y][x], sizeof(char), 1, fp);
        }
    }
}

void write_ascii_art(Image *image, FILE *fp) {
    fprintf(fp, "P2\n");
    fprintf(fp, "%d %d\n", image->width, image->height);
    fprintf(fp, "255\n");

    for (int y = 0; y < image->height; y++) {
        for (int x = 0; x < image->width; x++) {
            fprintf(fp, "%c", image->data[y][x]);
        }
        fprintf(fp, "\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s input.png output.txt\n", argv[0]);
        return 1;
    }

    FILE *fp_in = fopen(argv[1], "rb");
    if (fp_in == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    Image image;
    read_image(&image, fp_in);

    FILE *fp_out = fopen(argv[2], "w");
    if (fp_out == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(fp_in);
        return 1;
    }

    write_ascii_art(&image, fp_out);
    fclose(fp_in);
    fclose(fp_out);

    printf("Conversion complete.\n");
    return 0;
}