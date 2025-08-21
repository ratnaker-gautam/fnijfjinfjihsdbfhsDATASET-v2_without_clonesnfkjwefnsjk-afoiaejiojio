//Falcon-180B DATASET v1.0 Category: Image Steganography ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 512
#define HEIGHT 512
#define MAX_COLOR 255
#define MAX_HIDDEN_BYTES (WIDTH * HEIGHT * 3 / 8)

typedef struct {
    int r, g, b;
} Color;

Color color_from_byte(int b) {
    int r = (b >> 16) & 0xFF;
    int g = (b >> 8) & 0xFF;
    int b2 = b & 0xFF;
    return (Color) { r, g, b2 };
}

int color_to_byte(Color c) {
    int r = c.r;
    int g = c.g;
    int b = c.b;
    return (r << 16) | (g << 8) | b;
}

void hide_message(Color* pixels, int message_size, char* message) {
    int hidden_bytes = 0;
    int i = 0;
    while (hidden_bytes < message_size) {
        int r = rand() % MAX_COLOR;
        int g = rand() % MAX_COLOR;
        int b = rand() % MAX_COLOR;
        int index = (i / 3) * WIDTH + i % 3;
        if (index < WIDTH * HEIGHT * 3) {
            int shift = rand() % 7;
            int mask = ~(0x80 >> shift);
            int byte = (pixels[index].b & mask) | (message[hidden_bytes] << shift);
            pixels[index].b = byte;
            hidden_bytes++;
        }
        i++;
    }
}

void reveal_message(Color* pixels, int message_size) {
    int revealed_bytes = 0;
    int i = 0;
    while (revealed_bytes < message_size) {
        int r = 0;
        int g = 0;
        int b = 0;
        int index = (i / 3) * WIDTH + i % 3;
        if (index < WIDTH * HEIGHT * 3) {
            int shift = rand() % 7;
            int mask = ~(0x80 >> shift);
            int byte = (pixels[index].b & mask) ^ 0xFF;
            if (byte > 32 && byte < 127) {
                char c = byte;
                printf("%c", c);
                revealed_bytes++;
            }
        }
        i++;
    }
}

int main() {
    srand(time(NULL));
    Color pixels[WIDTH * HEIGHT];
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        int r = rand() % MAX_COLOR;
        int g = rand() % MAX_COLOR;
        int b = rand() % MAX_COLOR;
        pixels[i] = (Color) { r, g, b };
    }
    char message[] = "Hello, world!";
    int message_size = strlen(message);
    hide_message(pixels, message_size, message);
    reveal_message(pixels, message_size);
    return 0;
}