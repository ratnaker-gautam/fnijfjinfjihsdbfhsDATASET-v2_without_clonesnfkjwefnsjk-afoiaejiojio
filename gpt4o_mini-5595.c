//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_WIDTH 800
#define MAX_HEIGHT 600
#define MAX_COMMAND_LENGTH 50

typedef struct {
    unsigned char r, g, b;
} Pixel;

typedef struct {
    int width;
    int height;
    Pixel pixels[MAX_HEIGHT][MAX_WIDTH];
} Image;

void loadImage(Image *img, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    
    // Simple PPM file header parsing
    char buffer[16];
    fgets(buffer, sizeof(buffer), file);
    if (strncmp(buffer, "P6", 2) != 0) {
        printf("Unsupported file format\n");
        exit(1);
    }
    
    fscanf(file, "%d %d", &img->width, &img->height);
    fgets(buffer, sizeof(buffer), file); // Read the maximum color value
    fread(img->pixels, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

void saveImage(Image *img, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error saving file %s\n", filename);
        exit(1);
    }
    
    fprintf(file, "P6\n%d %d\n255\n", img->width, img->height);
    fwrite(img->pixels, sizeof(Pixel), img->width * img->height, file);
    fclose(file);
}

void invertColors(Image *img) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            img->pixels[i][j].r = 255 - img->pixels[i][j].r;
            img->pixels[i][j].g = 255 - img->pixels[i][j].g;
            img->pixels[i][j].b = 255 - img->pixels[i][j].b;
        }
    }
}

void grayscale(Image *img) {
    for (int i = 0; i < img->height; i++) {
        for (int j = 0; j < img->width; j++) {
            unsigned char gray = (img->pixels[i][j].r + img->pixels[i][j].g + img->pixels[i][j].b) / 3;
            img->pixels[i][j].r = gray;
            img->pixels[i][j].g = gray;
            img->pixels[i][j].b = gray;
        }
    }
}

void displayMenu() {
    printf("Image Editor Menu:\n");
    printf("1. Invert Colors\n");
    printf("2. Grayscale\n");
    printf("3. Save Image\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Image img;
    char filename[MAX_NAME_LENGTH];
    char command[MAX_COMMAND_LENGTH];
    
    printf("Welcome to the C Image Editor!\n");
    printf("Enter the filename of the image (PPM format): ");
    scanf("%s", filename);
    
    loadImage(&img, filename);
    
    int option;
    do {
        displayMenu();
        scanf("%d", &option);
        
        switch (option) {
            case 1:
                invertColors(&img);
                printf("Colors inverted!\n");
                break;
            case 2:
                grayscale(&img);
                printf("Image converted to grayscale!\n");
                break;
            case 3:
                printf("Enter a filename to save the image: ");
                scanf("%s", command);
                saveImage(&img, command);
                printf("Image saved as %s!\n", command);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid option, try again!\n");
        }
    } while (option != 4);
    
    return 0;
}