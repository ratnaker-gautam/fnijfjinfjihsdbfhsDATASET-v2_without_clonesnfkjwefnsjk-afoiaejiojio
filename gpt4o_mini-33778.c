//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 600
#define MAX_COLOR 255

typedef struct {
    unsigned char r;  // Red
    unsigned char g;  // Green
    unsigned char b;  // Blue
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_WIDTH][MAX_HEIGHT];
} Image;

void initializeImage(Image *img, int width, int height) {
    img->width = width;
    img->height = height;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            img->pixels[i][j].r = 0;
            img->pixels[i][j].g = 0;
            img->pixels[i][j].b = 0;
        }
    }
}

void displayImage(const Image *img) {
    printf("Displaying your digital tapestry of %dx%d pixels:\n", img->width, img->height);
    for (int j = 0; j < img->height; j++) {
        for (int i = 0; i < img->width; i++) {
            char colorChar = ' ';
            if (img->pixels[i][j].r > 128 || img->pixels[i][j].g > 128 || img->pixels[i][j].b > 128) {
                colorChar = '#'; // Consider it a bright pixel
            }
            printf("%c", colorChar);
        }
        printf("\n");
    }
}

void tintImage(Image *img, unsigned char r, unsigned char g, unsigned char b) {
    for (int i = 0; i < img->width; i++) {
        for (int j = 0; j < img->height; j++) {
            img->pixels[i][j].r = (img->pixels[i][j].r * r) / MAX_COLOR;
            img->pixels[i][j].g = (img->pixels[i][j].g * g) / MAX_COLOR;
            img->pixels[i][j].b = (img->pixels[i][j].b * b) / MAX_COLOR;
        }
    }
    printf("The tapestry hath been tinted!\n");
}

void invertColors(Image *img) {
    for (int i = 0; i < img->width; i++) {
        for (int j = 0; j < img->height; j++) {
            img->pixels[i][j].r = MAX_COLOR - img->pixels[i][j].r;
            img->pixels[i][j].g = MAX_COLOR - img->pixels[i][j].g;
            img->pixels[i][j].b = MAX_COLOR - img->pixels[i][j].b;
        }
    }
    printf("The colors of thine tapestry hath been inverted!\n");
}

void saveImage(const Image *img, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Alas! The tapestry could not be saved.\n");
        return;
    }
    fprintf(file, "P6\n%d %d\n%d\n", img->width, img->height, MAX_COLOR);
    for (int j = 0; j < img->height; j++) {
        for (int i = 0; i < img->width; i++) {
            fwrite(&img->pixels[i][j], sizeof(Pixel), 1, file);
        }
    }
    fclose(file);
    printf("The tapestry hath been saved as %s!\n", filename);
}

void createTapestry(Image *img) {
    // Create a simple pattern
    for (int i = 0; i < img->width; i++) {
        for (int j = 0; j < img->height; j++) {
            img->pixels[i][j].r = (i * 255) / img->width;
            img->pixels[i][j].g = (j * 255) / img->height;
            img->pixels[i][j].b = ((i + j) * 255) / (img->width + img->height);
        }
    }
    printf("A tapestry pattern hath been woven into existence!\n");
}

int main() {
    Image tapestry;
    initializeImage(&tapestry, 100, 100);
    createTapestry(&tapestry);
    displayImage(&tapestry);
    tintImage(&tapestry, 255, 0, 0); // Red tint
    displayImage(&tapestry);
    invertColors(&tapestry);
    displayImage(&tapestry);
    saveImage(&tapestry, "your_tapestry.ppm");

    return 0;
}