//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 1024
#define HEIGHT 768
#define MAX_COLOR_VALUE 255

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[HEIGHT][WIDTH];
} Image;

void initializeImage(Image *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            img->pixels[i][j].r = MAX_COLOR_VALUE; // A blush of love, pure white!
            img->pixels[i][j].g = MAX_COLOR_VALUE;
            img->pixels[i][j].b = MAX_COLOR_VALUE;
        }
    }
}

void displayImage(const Image *img) {
    printf("Behold the canvas of love, forever illuminated:\n");
    // Placeholder for display function, mocking pixel rendering
    for (int i = 0; i < HEIGHT; i += 100) {
        for (int j = 0; j < WIDTH; j += 100) {
            printf("P(%d,%d) RGB(%d,%d,%d)  ", j, i, img->pixels[i][j].r, img->pixels[i][j].g, img->pixels[i][j].b);
        }
        printf("\n");
    }
}

void applyGreyscale(Image *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            unsigned char grey = (img->pixels[i][j].r + img->pixels[i][j].g + img->pixels[i][j].b) / 3;
            img->pixels[i][j].r = grey;
            img->pixels[i][j].g = grey;
            img->pixels[i][j].b = grey;
        }
    }
    printf("The colors fade, such is love's decay...\n");
}

void invertColors(Image *img) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            img->pixels[i][j].r = MAX_COLOR_VALUE - img->pixels[i][j].r;
            img->pixels[i][j].g = MAX_COLOR_VALUE - img->pixels[i][j].g;
            img->pixels[i][j].b = MAX_COLOR_VALUE - img->pixels[i][j].b;
        }
    }
    printf("The light turns dark, a shadowed heart...\n");
}

void saveImage(const Image *img, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Alas! Could not save the treasure...\n");
        return;
    }
    fprintf(file, "P6\n%d %d\n%d\n", WIDTH, HEIGHT, MAX_COLOR_VALUE);
    fwrite(img->pixels, sizeof(Pixel), WIDTH * HEIGHT, file);
    fclose(file);
    printf("A token of our ardor has been saved as \"%s\".\n", filename);
}

int main() {
    Image img;
    initializeImage(&img);

    printf("Welcome, dear lovers of art!\n");
    displayImage(&img);

    char command[20];
    while (1) {
        printf("Enter command (greyscale / invert / save <filename> / exit): ");
        scanf("%s", command);

        if (strcmp(command, "greyscale") == 0) {
            applyGreyscale(&img);
            displayImage(&img);
        } else if (strcmp(command, "invert") == 0) {
            invertColors(&img);
            displayImage(&img);
        } else if (strcmp(command, "save") == 0) {
            char filename[100];
            scanf("%s", filename);
            saveImage(&img, filename);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("A confusion of hearts, I grasp not your words!\n");
        }
    }

    printf("Parting is such sweet sorrow, until we meet again...\n");
    return 0;
}