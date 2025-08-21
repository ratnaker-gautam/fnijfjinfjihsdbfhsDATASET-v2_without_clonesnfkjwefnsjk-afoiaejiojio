//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_COLOR 255
#define HIDDEN_MESSAGE_LENGTH 100

typedef struct {
    int r;
    int g;
    int b;
} Color;

void generate_random_color(Color *color) {
    color->r = rand() % MAX_COLOR;
    color->g = rand() % MAX_COLOR;
    color->b = rand() % MAX_COLOR;
}

void generate_random_colors(Color *colors, int length) {
    for (int i = 0; i < length; i++) {
        generate_random_color(&colors[i]);
    }
}

void generate_random_image(Color *image) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        generate_random_color(&image[i]);
    }
}

void hide_message(Color *image, char *message) {
    int message_length = strlen(message);
    int message_index = 0;

    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (message_index < message_length) {
            image[i].r = image[i].r + (int)message[message_index] % MAX_COLOR;
            image[i].g = image[i].g + (int)message[message_index] % MAX_COLOR;
            image[i].b = image[i].b + (int)message[message_index] % MAX_COLOR;
            message_index++;
        } else {
            message_index = 0;
        }
    }
}

void save_image(Color *image, char *filename) {
    FILE *file = fopen(filename, "wb");

    if (file == NULL) {
        printf("Error: could not save image.\n");
        exit(1);
    }

    fwrite(image, sizeof(Color), WIDTH * HEIGHT, file);

    fclose(file);
}

int main() {
    Color image[WIDTH * HEIGHT];
    Color hidden_message[HIDDEN_MESSAGE_LENGTH];

    generate_random_image(image);
    generate_random_colors(hidden_message, HIDDEN_MESSAGE_LENGTH);

    char *message = "Hello, world!";

    hide_message(image, message);

    save_image(image, "image.bmp");

    return 0;
}