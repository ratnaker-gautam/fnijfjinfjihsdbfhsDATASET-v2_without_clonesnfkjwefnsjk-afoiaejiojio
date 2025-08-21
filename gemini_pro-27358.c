//GEMINI-pro DATASET v1.0 Category: Image to ASCII art converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 1024

typedef struct {
    unsigned char r, g, b;
} pixel;

typedef struct {
    int width, height;
    pixel *data;
} image;

image *load_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    char header[2];
    fread(header, 2, 1, fp);
    if (strcmp(header, "BM") != 0) {
        fprintf(stderr, "Not a BMP file\n");
        fclose(fp);
        return NULL;
    }

    int offset;
    fread(&offset, 4, 1, fp);

    int width, height;
    fread(&width, 4, 1, fp);
    fread(&height, 4, 1, fp);

    int bits_per_pixel;
    fread(&bits_per_pixel, 2, 1, fp);
    if (bits_per_pixel != 24) {
        fprintf(stderr, "Not a 24-bit BMP file\n");
        fclose(fp);
        return NULL;
    }

    int padding = (4 - (width * 3) % 4) % 4;

    image *img = malloc(sizeof(image));
    img->width = width;
    img->height = height;
    img->data = malloc(width * height * sizeof(pixel));

    fseek(fp, offset, SEEK_SET);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fread(&img->data[i * width + j].b, 1, 1, fp);
            fread(&img->data[i * width + j].g, 1, 1, fp);
            fread(&img->data[i * width + j].r, 1, 1, fp);
        }
        fseek(fp, padding, SEEK_CUR);
    }

    fclose(fp);

    return img;
}

void free_image(image *img) {
    free(img->data);
    free(img);
}

void save_image(const char *filename, image *img) {
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        perror("fopen");
        return;
    }

    char header[2] = "BM";
    fwrite(header, 2, 1, fp);

    int offset = 54;
    fwrite(&offset, 4, 1, fp);

    int width = img->width;
    int height = img->height;
    fwrite(&width, 4, 1, fp);
    fwrite(&height, 4, 1, fp);

    int bits_per_pixel = 24;
    fwrite(&bits_per_pixel, 2, 1, fp);

    int compression = 0;
    fwrite(&compression, 4, 1, fp);

    int image_size = width * height * 3;
    fwrite(&image_size, 4, 1, fp);

    int x_resolution = 0;
    int y_resolution = 0;
    fwrite(&x_resolution, 4, 1, fp);
    fwrite(&y_resolution, 4, 1, fp);

    int num_colors = 0;
    int important_colors = 0;
    fwrite(&num_colors, 4, 1, fp);
    fwrite(&important_colors, 4, 1, fp);

    int padding = (4 - (width * 3) % 4) % 4;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            fwrite(&img->data[i * width + j].b, 1, 1, fp);
            fwrite(&img->data[i * width + j].g, 1, 1, fp);
            fwrite(&img->data[i * width + j].r, 1, 1, fp);
        }
        fwrite("\0\0\0", 1, padding, fp);
    }

    fclose(fp);
}

void grayscale(image *img) {
    for (int i = 0; i < img->width * img->height; i++) {
        unsigned char avg = (img->data[i].r + img->data[i].g + img->data[i].b) / 3;
        img->data[i].r = avg;
        img->data[i].g = avg;
        img->data[i].b = avg;
    }
}

void to_ascii(image *img, char *out, int width) {
    double scale = (double)width / img->width;
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < width; j++) {
            int x = (int)(j / scale);
            int y = (int)(i / scale);
            unsigned char avg = (img->data[y * img->width + x].r + img->data[y * img->width + x].g + img->data[y * img->width + x].b) / 3;
            double c = avg / 255.0;
            char ch = c < 0.2 ? ' ' : '█';
            out[i * width + j] = ch;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_image> <output_image>\n", argv[0]);
        return 1;
    }

    image *img = load_image(argv[1]);
    if (!img) {
        return 1;
    }

    grayscale(img);

    int width = 100;
    char *out = malloc(img->height * width + 1);
    out[img->height * width] = '\0';
    to_ascii(img, out, width);

    save_image(argv[2], out);

    free_image(img);
    free(out);

    return 0;
}