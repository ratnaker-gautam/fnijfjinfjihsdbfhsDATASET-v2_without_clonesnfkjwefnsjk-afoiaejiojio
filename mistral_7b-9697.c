//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char r;
    char g;
    char b;
} RGB;

void rgb_to_hex(RGB rgb, char* hex) {
    int r = rgb.r << 4;
    int b = rgb.b << 4;

    r |= rgb.r >> 4;
    b |= rgb.b >> 4;

    hex[0] = '0' + (r & 0xF);
    hex[1] = '0' + ((r >> 4) & 0xF);
    hex[2] = '0' + (rgb.r & 0xF);

    hex[3] = '0' + (b & 0xF);
    hex[4] = '0' + ((b >> 4) & 0xF);
    hex[5] = '0' + (rgb.b & 0xF);

    if (rgb.g > 0xF0) {
        hex[6] = 'A';
        hex[7] = '0' + ((rgb.g & 0xF0) >> 4);
    } else {
        hex[6] = '0';
        hex[7] = '0' + rgb.g;
    }

    if (rgb.g > 0xF) {
        hex[8] = 'A';
        hex[9] = '0' + ((rgb.g >> 4) & 0xF);
    } else {
        hex[8] = '0';
        hex[9] = '0' + rgb.g;
    }

    hex[10] = '0' + (rgb.b >> 4);
    hex[11] = '0' + (rgb.b & 0xF);
}

int main() {
    RGB rgb = {.r = 255, .g = 128, .b = 0};
    char hex[12];

    rgb_to_hex(rgb, hex);

    printf("%s\n", hex);

    return 0;
}