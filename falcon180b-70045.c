//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the colors
#define BLACK 0
#define WHITE 1
#define RED 2
#define GREEN 3
#define BLUE 4

// Define the image dimensions
#define WIDTH 100
#define HEIGHT 100

// Define the image data type
typedef struct {
    int x;
    int y;
    int color;
} Pixel;

// Define the image
Pixel image[WIDTH][HEIGHT];

// Initialize the image with random pixels
void init_image() {
    srand(time(NULL));

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            image[i][j].x = i;
            image[i][j].y = j;
            image[i][j].color = rand() % 5;
        }
    }
}

// Print the image
void print_image() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            switch (image[i][j].color) {
                case BLACK:
                    printf("  ");
                    break;
                case WHITE:
                    printf("██");
                    break;
                case RED:
                    printf("██");
                    break;
                case GREEN:
                    printf("██");
                    break;
                case BLUE:
                    printf("██");
                    break;
            }
        }
        printf("\n");
    }
}

// Save the image to a file
void save_image(char* filename) {
    FILE* file = fopen(filename, "w");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return;
    }

    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            switch (image[i][j].color) {
                case BLACK:
                    fprintf(file, "0");
                    break;
                case WHITE:
                    fprintf(file, "1");
                    break;
                case RED:
                    fprintf(file, "2");
                    break;
                case GREEN:
                    fprintf(file, "3");
                    break;
                case BLUE:
                    fprintf(file, "4");
                    break;
            }
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

// Main function
int main() {
    init_image();
    print_image();

    char filename[20];
    printf("Enter the filename: ");
    scanf("%s", filename);

    save_image(filename);

    return 0;
}