//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define MAX_COLORS 10

typedef struct Color
{
    int red;
    int green;
    int blue;
    int alpha;
} Color;

Color convert_color(char *color_code)
{
    Color color;

    // Extract the RGB values from the color code
    char *rgb_values = strchr(color_code, '(');
    rgb_values++;
    char *red_value = strchr(rgb_values, ',');
    int red = atoi(red_value);

    char *green_value = strchr(red_value + 1, ',');
    int green = atoi(green_value);

    char *blue_value = strchr(green_value + 1, ')');
    int blue = atoi(blue_value);

    // Set the color values
    color.red = red;
    color.green = green;
    color.blue = blue;
    color.alpha = 255;

    return color;
}

int main()
{
    char *color_code = "RGB(255, 255, 255)";

    Color color = convert_color(color_code);

    // Print the converted color
    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);
    printf("Alpha: %d\n", color.alpha);

    return 0;
}