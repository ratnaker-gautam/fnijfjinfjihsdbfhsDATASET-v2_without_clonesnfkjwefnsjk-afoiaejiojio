//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    unsigned char r, g, b;
} color;

typedef struct {
    int width, height;
    color *pixels;
} image;

void read_image(image *img, char *filename) {
    FILE *fp = fopen(filename, "rb");
    fscanf(fp, "P3\n%d %d\n255\n", &img->width, &img->height);
    img->pixels = malloc(sizeof(color) * img->width * img->height);
    for (int i = 0; i < img->width * img->height; i++) {
        fscanf(fp, "%hhu %hhu %hhu\n", &img->pixels[i].r, &img->pixels[i].g, &img->pixels[i].b);
    }
    fclose(fp);
}

void write_image(image *img, char *filename) {
    FILE *fp = fopen(filename, "wb");
    fprintf(fp, "P3\n%d %d\n255\n", img->width, img->height);
    for (int i = 0; i < img->width * img->height; i++) {
        fprintf(fp, "%d %d %d\n", img->pixels[i].r, img->pixels[i].g, img->pixels[i].b);
    }
    fclose(fp);
}

void brighten(image *img, int amount) {
    for (int i = 0; i < img->width * img->height; i++) {
        img->pixels[i].r = (int)img->pixels[i].r + amount > 255 ? 255 : (int)img->pixels[i].r + amount;
        img->pixels[i].g = (int)img->pixels[i].g + amount > 255 ? 255 : (int)img->pixels[i].g + amount;
        img->pixels[i].b = (int)img->pixels[i].b + amount > 255 ? 255 : (int)img->pixels[i].b + amount;
    }
}

void darken(image *img, int amount) {
    for (int i = 0; i < img->width * img->height; i++) {
        img->pixels[i].r = (int)img->pixels[i].r - amount < 0 ? 0 : (int)img->pixels[i].r - amount;
        img->pixels[i].g = (int)img->pixels[i].g - amount < 0 ? 0 : (int)img->pixels[i].g - amount;
        img->pixels[i].b = (int)img->pixels[i].b - amount < 0 ? 0 : (int)img->pixels[i].b - amount;
    }
}

void grayscale(image *img) {
    for (int i = 0; i < img->width * img->height; i++) {
        int avg = (img->pixels[i].r + img->pixels[i].g + img->pixels[i].b) / 3;
        img->pixels[i].r = avg;
        img->pixels[i].g = avg;
        img->pixels[i].b = avg;
    }
}

void invert(image *img) {
    for (int i = 0; i < img->width * img->height; i++) {
        img->pixels[i].r = 255 - img->pixels[i].r;
        img->pixels[i].g = 255 - img->pixels[i].g;
        img->pixels[i].b = 255 - img->pixels[i].b;
    }
}

void blur(image *img, int radius) {
    int size = radius * 2 + 1;
    color *tmp = malloc(sizeof(color) * img->width * img->height);
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            int r = 0, g = 0, b = 0;
            int count = 0;
            for (int k = -radius; k <= radius; k++) {
                for (int l = -radius; l <= radius; l++) {
                    int x = j + l;
                    int y = i + k;
                    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
                        r += img->pixels[y * img->width + x].r;
                        g += img->pixels[y * img->width + x].g;
                        b += img->pixels[y * img->width + x].b;
                        count++;
                    }
                }
            }
            tmp[i * img->width + j].r = r / count;
            tmp[i * img->width + j].g = g / count;
            tmp[i * img->width + j].b = b / count;
        }
    }
    memcpy(img->pixels, tmp, sizeof(color) * img->width * img->height);
    free(tmp);
}

void edge(image *img) {
    int size = 3;
    color *tmp = malloc(sizeof(color) * img->width * img->height);
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            int gx = 0, gy = 0;
            for (int k = -1; k <= 1; k++) {
                for (int l = -1; l <= 1; l++) {
                    int x = j + l;
                    int y = i + k;
                    if (x >= 0 && x < img->width && y >= 0 && y < img->height) {
                        gx += (img->pixels[y * img->width + x].r - img->pixels[i * img->width + j].r) * l;
                        gy += (img->pixels[y * img->width + x].r - img->pixels[i * img->width + j].r) * k;
                    }
                }
            }
            tmp[i * img->width + j].r = sqrt(gx * gx + gy * gy);
            tmp[i * img->width + j].g = sqrt(gx * gx + gy * gy);
            tmp[i * img->width + j].b = sqrt(gx * gx + gy * gy);
        }
    }
    memcpy(img->pixels, tmp, sizeof(color) * img->width * img->height);
    free(tmp);
}

void main() {
    char *input_filename = "input.ppm";
    char *output_filename = "output.ppm";
    image img;
    read_image(&img, input_filename);
    int choice;
    while (true) {
        printf("1. Brighten\n2. Darken\n3. Grayscale\n4. Invert\n5. Blur\n6. Edge\n7. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                int amount;
                printf("Enter the amount to brighten: ");
                scanf("%d", &amount);
                brighten(&img, amount);
                break;
            case 2:
                printf("Enter the amount to darken: ");
                scanf("%d", &amount);
                darken(&img, amount);
                break;
            case 3:
                grayscale(&img);
                break;
            case 4:
                invert(&img);
                break;
            case 5:
                int radius;
                printf("Enter the blur radius: ");
                scanf("%d", &radius);
                blur(&img, radius);
                break;
            case 6:
                edge(&img);
                break;
            case 7:
                write_image(&img, output_filename);
                return;
            default:
                printf("Invalid choice\n");
                break;
        }
    }
}