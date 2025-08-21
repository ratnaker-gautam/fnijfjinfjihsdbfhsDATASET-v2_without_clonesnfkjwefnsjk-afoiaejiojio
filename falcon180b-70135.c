//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_WIDTH 80
#define MAX_LINE_HEIGHT 24
#define MAX_IMAGE_SIZE (MAX_LINE_WIDTH * MAX_LINE_HEIGHT)

typedef struct {
    char *text;
    int width;
    int height;
    char *ascii_art;
} Image;

void generate_ascii_art(const char *text, int width, int height, char *ascii_art) {
    int i, j, k, l, m, n;
    int num_chars = strlen(text);
    int num_pixels = width * height;
    int pixel_value;
    int max_intensity = 0;

    for (i = 0; i < num_chars; i++) {
        if (isalpha(text[i])) {
            pixel_value = (int)text[i] - 65; // Convert from ASCII to 0-25
            max_intensity = max_intensity > pixel_value? max_intensity : pixel_value;
        }
    }

    for (i = 0; i < num_pixels; i++) {
        pixel_value = (int)(i * max_intensity / num_pixels);
        ascii_art[i] = pixel_value + 32; // Convert from 0-25 to ASCII 32-57
    }
}

void print_image(const char *ascii_art, int width, int height) {
    int i, j;

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c", ascii_art[i * width + j]);
        }
        printf("\n");
    }
}

int main() {
    char input_text[MAX_LINE_WIDTH];
    char ascii_art[MAX_IMAGE_SIZE];
    Image image;

    printf("Enter some text to convert to ASCII art:\n");
    fgets(input_text, MAX_LINE_WIDTH, stdin);
    input_text[strcspn(input_text, "\n")] = '\0'; // Remove newline character

    image.text = input_text;
    image.width = MAX_LINE_WIDTH;
    image.height = MAX_LINE_HEIGHT;

    generate_ascii_art(input_text, image.width, image.height, ascii_art);
    print_image(ascii_art, image.width, image.height);

    return 0;
}