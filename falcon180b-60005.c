//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80

// Function to print the ASCII art
void print_ascii_art(char *ascii_art) {
    int i = 0;
    while (ascii_art[i]!= '\0') {
        printf("%c", ascii_art[i]);
        i++;
        if (i % MAX_WIDTH == 0) {
            printf("\n");
        }
    }
}

// Function to convert the image to ASCII art
void convert_to_ascii_art(char *image_data, int width, int height, char *ascii_art) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            int pixel_value = image_data[(i * width) + j];
            switch (pixel_value) {
                case 0:
                    strcat(ascii_art, " ");
                    break;
                case 1:
                    strcat(ascii_art, ".");
                    break;
                case 2:
                    strcat(ascii_art, "o");
                    break;
                case 3:
                    strcat(ascii_art, "O");
                    break;
                case 4:
                    strcat(ascii_art, "+");
                    break;
                case 5:
                    strcat(ascii_art, "x");
                    break;
                case 6:
                    strcat(ascii_art, "#");
                    break;
                case 7:
                    strcat(ascii_art, "-");
                    break;
            }
        }
        strcat(ascii_art, "\n");
    }
}

int main() {
    // Read the image data from a file
    FILE *fp = fopen("image.data", "r");
    if (fp == NULL) {
        printf("Error reading image data.\n");
        exit(1);
    }
    char image_data[MAX_WIDTH * MAX_WIDTH];
    fread(image_data, sizeof(char), MAX_WIDTH * MAX_WIDTH, fp);
    fclose(fp);

    // Convert the image data to ASCII art
    char ascii_art[MAX_WIDTH * MAX_WIDTH * 2];
    convert_to_ascii_art(image_data, MAX_WIDTH, MAX_WIDTH, ascii_art);

    // Print the ASCII art
    print_ascii_art(ascii_art);

    return 0;
}