//Code Llama-13B DATASET v1.0 Category: Color Code Converter ; Style: minimalist
/*
 * color_converter.c
 *
 * A minimalist C program that converts between different color spaces.
 *
 * Usage: ./color_converter <color>
 *
 * Where <color> is a color in the format "r,g,b"
 *
 * Output: The converted color in the format "r,g,b"
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 2) {
        printf("Usage: ./color_converter <color>\n");
        return 1;
    }

    // Get the color argument
    char *color = argv[1];

    // Split the color string into its components
    char *r_str = strtok(color, ",");
    char *g_str = strtok(NULL, ",");
    char *b_str = strtok(NULL, ",");

    // Convert the color components to integers
    int r = atoi(r_str);
    int g = atoi(g_str);
    int b = atoi(b_str);

    // Convert the color to HSL
    float h, s, l;
    rgb_to_hsl(r, g, b, &h, &s, &l);

    // Convert the HSL color to RGB
    int new_r, new_g, new_b;
    hsl_to_rgb(h, s, l, &new_r, &new_g, &new_b);

    // Print the converted color
    printf("Converted color: %d,%d,%d\n", new_r, new_g, new_b);

    return 0;
}

// Function to convert RGB to HSL
void rgb_to_hsl(int r, int g, int b, float *h, float *s, float *l) {
    float max_rgb = fmaxf(fmaxf(r, g), b);
    float min_rgb = fminf(fminf(r, g), b);

    *h = (r == max_rgb) ? (g - b) / (max_rgb - min_rgb) : (r == min_rgb) ? 4 + (g - b) / (max_rgb - min_rgb) : 2 + (b - g) / (max_rgb - min_rgb);
    *s = (max_rgb - min_rgb) / max_rgb;
    *l = (max_rgb + min_rgb) / 2;
}

// Function to convert HSL to RGB
void hsl_to_rgb(float h, float s, float l, int *r, int *g, int *b) {
    float c = (1 - fabs(2 * l - 1)) * s;
    float x = c * (1 - fabs(fmod(h, 2) - 1));
    float m = l - c / 2;

    if (0 <= h && h < 1) {
        *r = 255 * (c + m);
        *g = 255 * (x + m);
        *b = 255 * m;
    } else if (1 <= h && h < 2) {
        *r = 255 * (x + m);
        *g = 255 * (c + m);
        *b = 255 * m;
    } else if (2 <= h && h < 3) {
        *r = 255 * m;
        *g = 255 * (c + m);
        *b = 255 * (x + m);
    } else if (3 <= h && h < 4) {
        *r = 255 * m;
        *g = 255 * (x + m);
        *b = 255 * (c + m);
    } else if (4 <= h && h < 5) {
        *r = 255 * (x + m);
        *g = 255 * m;
        *b = 255 * (c + m);
    } else {
        *r = 255 * (c + m);
        *g = 255 * m;
        *b = 255 * (x + m);
    }
}