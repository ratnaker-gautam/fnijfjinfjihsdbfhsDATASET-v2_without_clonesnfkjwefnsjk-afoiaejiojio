//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Function to convert RGB to hex
char* rgbToHex(int r, int g, int b) {
    char hex[7] = {0};
    sprintf(hex, "#%02X%02X%02X", r, g, b);
    return strdup(hex);
}

// Function to convert hex to RGB
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        *r = *g = *b = 0;
        return;
    }
    hex[0] = '\0';
    sscanf(hex+1, "%02X%02X%02X", r, g, b);
}

// Function to convert between color models
void convertColor(char* input, char** output) {
    char* hex = NULL;
    int r, g, b;
    if (sscanf(input, "RGB(%d,%d,%d)", &r, &g, &b) == 3) {
        hex = rgbToHex(r, g, b);
    } else if (sscanf(input, "#%02X%02X%02X", &r, &g, &b) == 3) {
        hex = strdup(input);
    } else {
        printf("Invalid input\n");
        exit(1);
    }
    *output = hex;
}

// Function to print usage
void printUsage() {
    printf("Usage: [color] [output]\n");
    printf("  [color]: Input color in RGB or hex format\n");
    printf("  [output]: Output file name\n");
}

int main(int argc, char* argv[]) {
    if (argc!= 4) {
        printUsage();
        return 1;
    }
    char* input = argv[1];
    char* output = argv[3];
    FILE* fp = fopen(output, "w");
    if (fp == NULL) {
        printf("Error opening file\n");
        return 1;
    }
    char* hex = NULL;
    convertColor(input, &hex);
    fprintf(fp, "%.6s\n", hex);
    fclose(fp);
    printf("Conversion successful\n");
    return 0;
}