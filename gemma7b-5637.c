//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_COLOR_NAME_LENGTH 255

typedef struct Color
{
    char name[MAX_COLOR_NAME_LENGTH];
    int r, g, b, a;
} Color;

Color color_from_string(char *color_str)
{
    Color color;

    // Parse the color string into individual components
    char *components = strchr(color_str, ',');
    int num_components = components ? 3 : 1;

    // Set the color name
    strncpy(color.name, color_str, MAX_COLOR_NAME_LENGTH - 1);

    // Set the RGB and A values
    if (num_components == 3)
    {
        char *r_str = components + 1;
        color.r = atoi(r_str);

        char *g_str = strchr(r_str, ',') + 1;
        color.g = atoi(g_str);

        char *b_str = strchr(g_str, ',') + 1;
        color.b = atoi(b_str);

        char *a_str = strchr(b_str, ')') + 1;
        color.a = atoi(a_str);
    }
    else
    {
        color.r = color.g = color.b = color.a = 255;
    }

    return color;
}

int main()
{
    char *color_str = "RGB(255, 255, 255), rgba(0, 0, 0, 50)";

    Color color = color_from_string(color_str);

    printf("Color name: %s\n", color.name);
    printf("RGB values: (%d, %d, %d)\n", color.r, color.g, color.b);
    printf("RGBA values: (%d, %d, %d, %d)\n", color.r, color.g, color.b, color.a);

    return 0;
}