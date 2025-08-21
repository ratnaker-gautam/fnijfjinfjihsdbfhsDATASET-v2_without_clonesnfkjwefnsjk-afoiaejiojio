//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HEIGHT 100
#define WIDTH 100
#define CHAR_SET_SIZE 256

char image[HEIGHT][WIDTH]; // image data
char ascii_art[HEIGHT * WIDTH]; // ascii art data
int char_set[CHAR_SET_SIZE]; // character set

// Initialize character set with ASCII characters
void init_char_set() {
    for (int i = 0; i < CHAR_SET_SIZE; i++) {
        char_set[i] = i;
    }
}

// Load image data from file
void load_image(char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error loading image file.\n");
        exit(1);
    }

    fseek(fp, 0, SEEK_END);
    int size = ftell(fp);
    rewind(fp);

    fread(image, sizeof(char), size, fp);

    fclose(fp);
}

// Convert image data to ASCII art
void image_to_ascii() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int gray = (image[i][j] + 128) / 2;
            int index = gray * CHAR_SET_SIZE / 256;

            ascii_art[i * WIDTH + j] = char_set[index % CHAR_SET_SIZE];
        }
    }
}

// Save ASCII art to file
void save_ascii(char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error saving ASCII art file.\n");
        exit(1);
    }

    int size = fwrite(ascii_art, sizeof(char), HEIGHT * WIDTH, fp);

    fclose(fp);

    if (size!= HEIGHT * WIDTH) {
        printf("Error writing ASCII art file.\n");
        exit(1);
    }
}

// Main function
int main(int argc, char** argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_image> <output_ascii>\n", argv[0]);
        exit(1);
    }

    load_image(argv[1]);
    image_to_ascii();
    save_ascii(argv[2]);

    return 0;
}