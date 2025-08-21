//MISTRAL-7B DATASET v1.0 Category: Color Code Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void rgb2hex(unsigned char r, unsigned char g, unsigned char b, char* hex) {
    unsigned char c1, c2, c3;

    c1 = r >> 4;
    c2 = r & 0xF;
    if (c1 < 10)
        hex[0] = '0' + c1;
    else
        hex[0] = 'A' + (c1 - 10);

    c1 = g >> 4;
    c2 = g & 0xF;
    hex[1] = '0' + c1;
    hex[2] = '0' + c2;

    c1 = b >> 4;
    c2 = b & 0xF;
    hex[3] = '0' + c1;
    hex[4] = '0' + c2;

    if (r > 0x3F)
        hex[5] = ':';
    if (g > 0x3F)
        hex[6] = ':';
    if (b > 0x3F)
        hex[7] = ':';
}

int main(int argc, char* argv[]) {
    unsigned char r, g, b;
    char hex[9];

    if (argc != 4) {
        printf("Usage: %s <Red> <Green> <Blue>\n", argv[0]);
        return 1;
    }

    r = strtoul(argv[1], NULL, 16);
    if (r > 0xFF) {
        printf("Invalid Red value.\n");
        return 1;
    }

    g = strtoul(argv[2], NULL, 16);
    if (g > 0xFF) {
        printf("Invalid Green value.\n");
        return 1;
    }

    b = strtoul(argv[3], NULL, 16);
    if (b > 0xFF) {
        printf("Invalid Blue value.\n");
        return 1;
    }

    rgb2hex(r, g, b, hex);
    printf("RGB: %d, %d, %d -> Hex: #%s\n", r, g, b, hex);

    return 0;
}