//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEIGHT 600
#define MAX_WIDTH 800
#define MAX_FILENAME_LEN 256

typedef struct {
    int width;
    int height;
    unsigned char pixel[MAX_HEIGHT][MAX_WIDTH][3]; // RGB values
} Image;

void displayMenu() {
    printf("Welcome to the Medieval Image Editor!\n");
    printf("1. Load Image\n");
    printf("2. Display Image\n");
    printf("3. Apply Grayscale Spell\n");
    printf("4. Resize Kingdom\n");
    printf("5. Save Image\n");
    printf("6. Exit\n");
}

int loadImage(const char *filename, Image *img) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Could not open file %s for reading.\n", filename);
        return 0;
    }

    fread(&img->width, sizeof(int), 1, file);
    fread(&img->height, sizeof(int), 1, file);
    fread(img->pixel, sizeof(unsigned char), img->width * img->height * 3, file);
    fclose(file);
    printf("Image %s loaded successfully!\n", filename);
    return 1;
}

void displayImage(const Image *img) {
    printf("Displaying image of size %dx%d\n", img->width, img->height);
}

void applyGrayscale(Image *img) {
    for (int y = 0; y < img->height; y++) {
        for (int x = 0; x < img->width; x++) {
            unsigned char r = img->pixel[y][x][0];
            unsigned char g = img->pixel[y][x][1];
            unsigned char b = img->pixel[y][x][2];
            unsigned char gray = (r + g + b) / 3;
            img->pixel[y][x][0] = gray;
            img->pixel[y][x][1] = gray;
            img->pixel[y][x][2] = gray;
        }
    }
    printf("Grayscale spell has been applied to the image.\n");
}

void resizeImage(Image *img, int newWidth, int newHeight) {
    Image tempImg = { newWidth, newHeight };

    for (int y = 0; y < newHeight; y++) {
        for (int x = 0; x < newWidth; x++) {
            int srcX = x * img->width / newWidth;
            int srcY = y * img->height / newHeight;
            tempImg.pixel[y][x][0] = img->pixel[srcY][srcX][0];
            tempImg.pixel[y][x][1] = img->pixel[srcY][srcX][1];
            tempImg.pixel[y][x][2] = img->pixel[srcY][srcX][2];
        }
    }
    *img = tempImg;
    printf("The kingdom size has been resized to %dx%d.\n", newWidth, newHeight);
}

int saveImage(const char *filename, const Image *img) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Could not open file %s for writing.\n", filename);
        return 0;
    }

    fwrite(&img->width, sizeof(int), 1, file);
    fwrite(&img->height, sizeof(int), 1, file);
    fwrite(img->pixel, sizeof(unsigned char), img->width * img->height * 3, file);
    fclose(file);
    printf("Image saved as %s successfully!\n", filename);
    return 1;
}

int main() {
    Image img = {0};
    char filename[MAX_FILENAME_LEN];
    int choice;
    int newWidth, newHeight;

    while (1) {
        displayMenu();
        printf("Choose thy command: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the name of the image file: ");
                scanf("%s", filename);
                loadImage(filename, &img);
                break;
            case 2:
                displayImage(&img);
                break;
            case 3:
                applyGrayscale(&img);
                break;
            case 4:
                printf("Enter new width and height of the kingdom: ");
                scanf("%d %d", &newWidth, &newHeight);
                resizeImage(&img, newWidth, newHeight);
                break;
            case 5:
                printf("Enter the name to save the image: ");
                scanf("%s", filename);
                saveImage(filename, &img);
                break;
            case 6:
                printf("Farewell, brave editor!\n");
                exit(0);
            default:
                printf("Alas! That is not a valid choice, noble squire.\n");
        }
    }

    return 0;
}