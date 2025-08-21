//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_SET_SIZE 96

// Function to print the ASCII art
void print_ascii_art(char ascii_art[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            printf("%c", ascii_art[i][j]);
        }
        printf("\n");
    }
}

// Function to convert image to ASCII art
void image_to_ascii_art(char image[HEIGHT][WIDTH], char ascii_art[HEIGHT][WIDTH]) {
    int i, j;
    for (i = 0; i < HEIGHT; ++i) {
        for (j = 0; j < WIDTH; ++j) {
            int gray = (image[i][j] + 128) / 2;
            ascii_art[i][j] = (gray % 6) + 32;
        }
    }
}

// Function to save ASCII art to file
void save_ascii_art_to_file(char ascii_art[HEIGHT][WIDTH], char* filename) {
    FILE* file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }
    fwrite(ascii_art, sizeof(char), HEIGHT * WIDTH, file);
    fclose(file);
    printf("ASCII art saved to file '%s'.\n", filename);
}

int main() {
    char image[HEIGHT][WIDTH];
    char ascii_art[HEIGHT][WIDTH];

    // Initialize image with random values
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            image[i][j] = rand() % 256;
        }
    }

    // Convert image to ASCII art
    image_to_ascii_art(image, ascii_art);

    // Print ASCII art
    print_ascii_art(ascii_art);

    // Save ASCII art to file
    char filename[100];
    printf("Enter filename to save ASCII art: ");
    scanf("%s", filename);
    save_ascii_art_to_file(ascii_art, filename);

    return 0;
}