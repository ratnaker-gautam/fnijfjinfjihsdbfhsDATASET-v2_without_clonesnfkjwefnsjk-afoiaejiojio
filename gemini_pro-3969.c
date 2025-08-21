//GEMINI-pro DATASET v1.0 Category: Image Steganography ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define WIDTH  1024
#define HEIGHT 768

typedef struct {
    char r;
    char g;
    char b;
} Pixel;

uint8_t *read_image(const char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    uint8_t *data = malloc(WIDTH * HEIGHT * 3);
    if (data == NULL) {
        fclose(fp);
        return NULL;
    }

    fread(data, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);

    return data;
}

void write_image(const char *filename, const uint8_t *data) {
    FILE *fp = fopen(filename, "wb");
    if (fp == NULL) {
        return;
    }

    fwrite(data, 1, WIDTH * HEIGHT * 3, fp);
    fclose(fp);
}

void hide_message(uint8_t *data, const char *message) {
    int message_length = strlen(message);
    int i = 0;

    while (message[i] != '\0') {
        char character = message[i];
        int mask = 0x01;

        for (int j = 0; j < 8; j++) {
            int bit = (character >> j) & mask;
            data[i * 8 + j] = (data[i * 8 + j] & 0xFE) | bit;
        }

        i++;
    }
}

char *extract_message(const uint8_t *data) {
    int message_length = 0;

    for (int i = 0; i < WIDTH * HEIGHT * 3; i++) {
        if ((data[i] & 0x01) == 0) {
            message_length++;
        } else {
            break;
        }
    }

    char *message = malloc(message_length + 1);
    if (message == NULL) {
        return NULL;
    }

    int i = 0;
    int j = 0;
    char character = 0;

    while (j < message_length) {
        char bit = data[i * 8 + j] & 0x01;
        character = (character << 1) | bit;

        j++;

        if (j == 8) {
            message[i] = character;
            i++;
            character = 0;
            j = 0;
        }
    }

    message[i] = '\0';

    return message;
}

int main() {
    uint8_t *data = read_image("image.bmp");
    if (data == NULL) {
        printf("Error reading image\n");
        return 1;
    }

    char *message = "Surprise! This image contains a secret message.";
    hide_message(data, message);

    write_image("stego_image.bmp", data);

    free(data);

    data = read_image("stego_image.bmp");
    if (data == NULL) {
        printf("Error reading image\n");
        return 1;
    }

    message = extract_message(data);
    if (message == NULL) {
        printf("Error extracting message\n");
        return 1;
    }

    printf("Secret message: %s\n", message);

    free(data);
    free(message);

    return 0;
}