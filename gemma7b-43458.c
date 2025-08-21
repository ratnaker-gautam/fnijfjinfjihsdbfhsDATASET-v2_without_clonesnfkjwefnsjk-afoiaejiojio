//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Color
{
    int red;
    int green;
    int blue;
} Color;

Color convert_color(char *color_code)
{
    Color color;
    char *rgb_str = NULL;

    // Extract the RGB values from the color code
    rgb_str = strstr(color_code, "rgb(");
    if (rgb_str)
    {
        rgb_str += 4;
        color.red = atoi(rgb_str);

        rgb_str = strstr(rgb_str, ",");
        if (rgb_str)
        {
            rgb_str++;
            color.green = atoi(rgb_str);

            rgb_str = strstr(rgb_str, ")");
            if (rgb_str)
            {
                rgb_str++;
                color.blue = atoi(rgb_str);
            }
        }
    }

    return color;
}

int main()
{
    char *color_code = "rgb(255, 255, 255)";
    Color color = convert_color(color_code);

    printf("Red: %d\n", color.red);
    printf("Green: %d\n", color.green);
    printf("Blue: %d\n", color.blue);

    return 0;
}