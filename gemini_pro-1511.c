//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: mathematical
/*
 * RGB to CMYK Conversion
 *
 * The following program converts a given RGB color to its CMYK equivalent.
 *
 * The conversion is done in the following steps:
 *
 * 1. Convert the RGB values to the range 0-1.
 * 2. Find the minimum and maximum RGB values.
 * 3. Calculate the CMY values as follows:
 *    C = 1 - R
 *    M = 1 - G
 *    Y = 1 - B
 * 4. Calculate the K value as follows:
 *    K = 1 - max(R, G, B)
 *
 * The resulting CMYK values are then printed to the console.
 */

#include <stdio.h>

int main()
{
    // Define the RGB color values.
    int r = 255;
    int g = 128;
    int b = 0;

    // Convert the RGB values to the range 0-1.
    double r_normalized = r / 255.0;
    double g_normalized = g / 255.0;
    double b_normalized = b / 255.0;

    // Find the minimum and maximum RGB values.
    double min_rgb = fmin(r_normalized, fmin(g_normalized, b_normalized));
    double max_rgb = fmax(r_normalized, fmax(g_normalized, b_normalized));

    // Calculate the CMY values.
    double c = 1 - r_normalized;
    double m = 1 - g_normalized;
    double y = 1 - b_normalized;

    // Calculate the K value.
    double k = 1 - max_rgb;

    // Print the CMYK values to the console.
    printf("CMYK: (%.2f, %.2f, %.2f, %.2f)\n", c, m, y, k);

    return 0;
}