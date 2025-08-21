//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_INPUT 20
#define MAX_CONFIG_OPTIONS 5

typedef enum {
    RGB,
    HEX,
    HSV,
    CMYK,
    HSL
} ColorFormat;

typedef struct {
    ColorFormat format;
    char colorInput[MAX_COLOR_INPUT];
} ColorConfig;

void printUsage() {
    printf("Usage: color_converter [--format] [format] [colorInput]\n");
    printf("Available formats:\n");
    printf("  rgb   - RGB Format (e.g. 255,0,0)\n");
    printf("  hex   - Hexadecimal Format (e.g. #FF0000)\n");
    printf("  hsv   - HSV Format (e.g. 0,100,100)\n");
    printf("  cmyk  - CMYK Format (e.g. 0,1,1,0)\n");
    printf("  hsl   - HSL Format (e.g. 0,100,50)\n");
}

ColorConfig parseArgs(int argc, char *argv[]) {
    ColorConfig config = {RGB, ""};
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--format") == 0 && i + 1 < argc) {
            i++;
            if (strcmp(argv[i], "rgb") == 0) config.format = RGB;
            else if (strcmp(argv[i], "hex") == 0) config.format = HEX;
            else if (strcmp(argv[i], "hsv") == 0) config.format = HSV;
            else if (strcmp(argv[i], "cmyk") == 0) config.format = CMYK;
            else if (strcmp(argv[i], "hsl") == 0) config.format = HSL;
            else {
                printf("Unknown format: %s\n", argv[i]);
                printUsage();
                exit(EXIT_FAILURE);
            }
        } else {
            strncpy(config.colorInput, argv[i], MAX_COLOR_INPUT - 1);
            config.colorInput[MAX_COLOR_INPUT - 1] = '\0'; // Ensure null termination
        }
    }

    if (strlen(config.colorInput) == 0) {
        printf("Error: No color input provided.\n");
        printUsage();
        exit(EXIT_FAILURE);
    }

    return config;
}

void convertHexToRGB(char *hex, int *r, int *g, int *b) {
    sscanf(hex + 1, "%02x%02x%02x", r, g, b);
}

void convertRGBToHex(int r, int g, int b, char *hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

void printColor(int r, int g, int b) {
    printf("RGB: (%d, %d, %d)\n", r, g, b);
}

int main(int argc, char *argv[]) {
    ColorConfig config = parseArgs(argc, argv);
    
    if (config.format == HEX) {
        int r, g, b;
        convertHexToRGB(config.colorInput, &r, &g, &b);
        printColor(r, g, b);
    } else if (config.format == RGB) {
        int r, g, b;
        sscanf(config.colorInput, "%d,%d,%d", &r, &g, &b);
        char hex[MAX_COLOR_INPUT];
        convertRGBToHex(r, g, b, hex);
        printf("Hex: %s\n", hex);
        printColor(r, g, b);
    } else {
        printf("Format conversion for this type is not yet implemented.\n");
    }

    return EXIT_SUCCESS;
}