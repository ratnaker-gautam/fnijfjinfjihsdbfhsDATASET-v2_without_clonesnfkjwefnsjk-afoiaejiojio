//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 800
#define MAX_HEIGHT 600

typedef struct {
    unsigned char r;
    unsigned char g;
    unsigned char b;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void load_image(const char *filename, Image *img) {
    FILE *f = fopen(filename, "rb");
    if (!f) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(1);
    }

    // Simple binary PPM image format read
    fscanf(f, "P6\n%d %d\n255\n", &img->width, &img->height);
    fread(img->pixels, sizeof(Pixel), img->width * img->height, f);
    fclose(f);
}

void save_image(const char *filename, Image *img) {
    FILE *f = fopen(filename, "wb");
    if (!f) {
        fprintf(stderr, "Error saving file: %s\n", filename);
        exit(1);
    }

    fprintf(f, "P6\n%d %d\n255\n", img->width, img->height);
    fwrite(img->pixels, sizeof(Pixel), img->width * img->height, f);
    fclose(f);
}

void invert_colors(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            img->pixels[y][x].r = 255 - img->pixels[y][x].r;
            img->pixels[y][x].g = 255 - img->pixels[y][x].g;
            img->pixels[y][x].b = 255 - img->pixels[y][x].b;
        }
    }
}

void grayscale(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            unsigned char avg = (img->pixels[y][x].r + img->pixels[y][x].g + img->pixels[y][x].b) / 3;
            img->pixels[y][x].r = avg;
            img->pixels[y][x].g = avg;
            img->pixels[y][x].b = avg;
        }
    }
}

void blur_image(Image *img) {
    Image temp = *img;
    int kernel_size = 3;

    for (int y = 1; y < img->height - 1; y++) {
        for (int x = 1; x < img->width - 1; x++) {
            int r = 0, g = 0, b = 0, count = 0;

            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    Pixel p = temp.pixels[y + ky][x + kx];
                    r += p.r;
                    g += p.g;
                    b += p.b;
                    count++;
                }
            }

            img->pixels[y][x].r = r / count;
            img->pixels[y][x].g = g / count;
            img->pixels[y][x].b = b / count;
        }
    }
}

void print_image_stats(Image *img) {
    long total_r = 0, total_g = 0, total_b = 0;
    int pixel_count = img->width * img->height;

    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            total_r += img->pixels[y][x].r;
            total_g += img->pixels[y][x].g;
            total_b += img->pixels[y][x].b;
        }
    }

    printf("Image Statistics\n");
    printf("-----------------\n");
    printf("Total Pixels: %d\n", pixel_count);
    printf("Average Red : %.2f\n", total_r / (float)pixel_count);
    printf("Average Green : %.2f\n", total_g / (float)pixel_count);
    printf("Average Blue : %.2f\n", total_b / (float)pixel_count);
}

void display_menu() {
    printf("\nImage Editor Menu:\n");
    printf("1. Load Image\n");
    printf("2. Save Image\n");
    printf("3. Invert Colors\n");
    printf("4. Convert to Grayscale\n");
    printf("5. Blur Image\n");
    printf("6. View Image Statistics\n");
    printf("7. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Image img;
    int choice;
    char filename[256];

    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter filename to load: ");
                scanf("%s", filename);
                load_image(filename, &img);
                break;
            case 2:
                printf("Enter filename to save: ");
                scanf("%s", filename);
                save_image(filename, &img);
                break;
            case 3:
                invert_colors(&img);
                printf("Colors inverted.\n");
                break;
            case 4:
                grayscale(&img);
                printf("Converted to grayscale.\n");
                break;
            case 5:
                blur_image(&img);
                printf("Image blurred.\n");
                break;
            case 6:
                print_image_stats(&img);
                break;
            case 7:
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }

    return 0;
}