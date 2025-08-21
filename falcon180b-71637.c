//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>
#include <limits.h>

#define IMAGE_WIDTH 512
#define IMAGE_HEIGHT 512
#define IMAGE_SIZE (IMAGE_WIDTH * IMAGE_HEIGHT)
#define MAX_MESSAGE_SIZE (IMAGE_SIZE * 3 / 4)
#define MAX_HIDDEN_CHARS (MAX_MESSAGE_SIZE / 2)

typedef unsigned char byte;

void generate_image(byte* image) {
    int i, j;
    for (i = 0; i < IMAGE_HEIGHT; i++) {
        for (j = 0; j < IMAGE_WIDTH; j++) {
            image[i * IMAGE_WIDTH + j] = rand() % 256;
        }
    }
}

void hide_message(byte* image, char* message) {
    int message_size = strlen(message);
    int hidden_chars = 0;
    int i, j, k;

    while (hidden_chars < MAX_HIDDEN_CHARS) {
        i = rand() % IMAGE_WIDTH;
        j = rand() % IMAGE_HEIGHT;
        k = rand() % 3;

        if (k == 0) {
            if (image[(j * IMAGE_WIDTH + i) * 3] < 128) {
                image[(j * IMAGE_WIDTH + i) * 3] += 1;
            }
        } else if (k == 1) {
            if (image[(j * IMAGE_WIDTH + i) * 3 + 1] < 128) {
                image[(j * IMAGE_WIDTH + i) * 3 + 1] += 1;
            }
        } else {
            if (image[(j * IMAGE_WIDTH + i) * 3 + 2] < 128) {
                image[(j * IMAGE_WIDTH + i) * 3 + 2] += 1;
            }
        }

        hidden_chars++;
    }
}

void save_image(char* filename, byte* image) {
    FILE* f = fopen(filename, "wb");
    if (!f) {
        printf("Error: could not open output file.\n");
        exit(1);
    }

    fwrite(image, sizeof(byte), IMAGE_SIZE, f);
    fclose(f);
}

int main() {
    srand(time(NULL));

    byte image[IMAGE_SIZE];
    generate_image(image);

    char message[MAX_MESSAGE_SIZE];
    printf("Enter your message (max %d characters):\n", MAX_MESSAGE_SIZE - 1);
    fgets(message, MAX_MESSAGE_SIZE, stdin);
    message[strcspn(message, "\n")] = '\0';

    hide_message(image, message);

    char output_filename[256];
    printf("Enter output filename:\n");
    fgets(output_filename, 256, stdin);
    output_filename[strcspn(output_filename, "\n")] = '\0';

    save_image(output_filename, image);

    printf("Image saved as %s.\n", output_filename);

    return 0;
}