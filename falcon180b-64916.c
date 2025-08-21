//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define HEIGHT 100
#define WIDTH 200

// Function declarations
void print_ascii_art(char* ascii_art);
void generate_ascii_art(char* image_data);

int main() {
    char image_data[HEIGHT * WIDTH];

    // Read image data from file
    FILE* fp = fopen("image.data", "rb");
    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        return 1;
    }

    fread(image_data, sizeof(char), HEIGHT * WIDTH, fp);
    fclose(fp);

    // Generate ASCII art from image data
    generate_ascii_art(image_data);

    return 0;
}

// Function to print ASCII art
void print_ascii_art(char* ascii_art) {
    int i = 0;
    while (ascii_art[i]!= '\0') {
        printf("%c", ascii_art[i]);
        i++;
    }
}

// Function to generate ASCII art from image data
void generate_ascii_art(char* image_data) {
    int i = 0;
    while (i < HEIGHT * WIDTH) {
        int pixel_value = image_data[i] / 16;
        int intensity = image_data[i] % 16;

        // Convert pixel value to ASCII character
        switch (pixel_value) {
            case 0:
                printf(" ");
                break;
            case 1:
                printf("*");
                break;
            case 2:
                printf(".");
                break;
            case 3:
                printf("o");
                break;
            case 4:
                printf("#");
                break;
            case 5:
                printf("+");
                break;
            case 6:
                printf("-");
                break;
            case 7:
                printf("=");
                break;
            case 8:
                printf("@");
                break;
            case 9:
                printf("$");
                break;
            case 10:
                printf("%");
                break;
            case 11:
                printf("&");
                break;
            case 12:
                printf("*");
                break;
            case 13:
                printf(":");
                break;
            case 14:
                printf(";");
                break;
            case 15:
                printf(",");
                break;
        }

        // Adjust intensity of ASCII character
        if (intensity > 0) {
            printf("\033[31m"); // Set color to red
        } else if (intensity < 0) {
            printf("\033[32m"); // Set color to green
        }

        i++;
    }
}