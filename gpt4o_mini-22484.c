//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_WIDTH 1024
#define MAX_HEIGHT 768

typedef struct {
    uint8_t r, g, b;
} Pixel;

typedef struct {
    Pixel pixels[MAX_WIDTH][MAX_HEIGHT];
    int width;
    int height;
} Image;

void load_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }
    if (fread(&img->width, sizeof(int), 1, file) != 1 || 
        fread(&img->height, sizeof(int), 1, file) != 1) {
        fprintf(stderr, "Error reading image dimensions\n");
        fclose(file);
        exit(1);
    }

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            fread(&img->pixels[x][y], sizeof(Pixel), 1, file);
        }
    }
    fclose(file);
}

void save_image(const char *filename, Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }
    fwrite(&img->width, sizeof(int), 1, file);
    fwrite(&img->height, sizeof(int), 1, file);
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            fwrite(&img->pixels[x][y], sizeof(Pixel), 1, file);
        }
    }
    fclose(file);
}

void invert_colors(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[x][y].r = 255 - img->pixels[x][y].r;
            img->pixels[x][y].g = 255 - img->pixels[x][y].g;
            img->pixels[x][y].b = 255 - img->pixels[x][y].b;
        }
    }
}

void grayscale(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            uint8_t gray = (uint8_t)(0.299 * img->pixels[x][y].r +
                                     0.587 * img->pixels[x][y].g +
                                     0.114 * img->pixels[x][y].b);
            img->pixels[x][y].r = gray;
            img->pixels[x][y].g = gray;
            img->pixels[x][y].b = gray;
        }
    }
}

void print_image_info(Image *img) {
    printf("Image Width: %d\n", img->width);
    printf("Image Height: %d\n", img->height);
}

void print_menu() {
    printf("Image Editor Menu:\n");
    printf("1. Load Image\n");
    printf("2. Invert Colors\n");
    printf("3. Convert to Grayscale\n");
    printf("4. Save Image\n");
    printf("5. Print Image Info\n");
    printf("6. Exit\n");
}

int main() {
    Image img;
    int choice = 0;
    char filename[256];

    while (1) {
        print_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter filename to load: ");
                scanf("%s", filename);
                load_image(filename, &img);
                break;
            case 2:
                invert_colors(&img);
                printf("Colors inverted!\n");
                break;
            case 3:
                grayscale(&img);
                printf("Converted to grayscale!\n");
                break;
            case 4:
                printf("Enter filename to save: ");
                scanf("%s", filename);
                save_image(filename, &img);
                printf("Image saved!\n");
                break;
            case 5:
                print_image_info(&img);
                break;
            case 6:
                printf("Exiting.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}