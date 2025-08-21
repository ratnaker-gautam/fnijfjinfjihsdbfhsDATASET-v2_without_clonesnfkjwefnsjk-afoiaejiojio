//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to convert RGB color to hexadecimal format
void rgbToHex(int r, int g, int b, char* hex) {
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// Function to convert hexadecimal format to RGB color
void hexToRgb(char* hex, int* r, int* g, int* b) {
    if (strlen(hex)!= 7 || hex[0]!= '#') {
        printf("Invalid hexadecimal color code.\n");
        exit(1);
    }
    sscanf(hex+1, "%02x%02x%02x", r, g, b);
}

// Function to print usage instructions
void usage() {
    printf("Usage:./color_converter [input_color] [output_color]\n");
    printf("Where:\n");
    printf("    input_color = RGB or hexadecimal color code\n");
    printf("    output_color = RGB or hexadecimal color code\n");
}

int main(int argc, char** argv) {
    if (argc!= 4) {
        usage();
        exit(1);
    }

    // Convert input color to RGB format
    int input_r, input_g, input_b;
    if (argv[1][0] == '#') {
        hexToRgb(argv[1], &input_r, &input_g, &input_b);
    } else {
        sscanf(argv[1], "%d,%d,%d", &input_r, &input_g, &input_b);
    }

    // Convert output color to RGB format
    int output_r, output_g, output_b;
    if (argv[3][0] == '#') {
        hexToRgb(argv[3], &output_r, &output_g, &output_b);
    } else {
        sscanf(argv[3], "%d,%d,%d", &output_r, &output_g, &output_b);
    }

    // Convert RGB to hexadecimal format
    char output_hex[8];
    rgbToHex(output_r, output_g, output_b, output_hex);

    // Print the result
    printf("Input color: %s\n", argv[1]);
    printf("Output color: %s\n", output_hex);

    return 0;
}