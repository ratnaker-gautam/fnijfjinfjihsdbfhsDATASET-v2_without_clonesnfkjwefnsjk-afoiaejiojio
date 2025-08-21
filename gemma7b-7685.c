//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char input_color_code[20];
    int red, green, blue, alpha;

    printf("Enter the RGB color code (e.g. 255,255,255): ");
    scanf("%s", input_color_code);

    // Parse the input color code into individual components
    red = atoi(strtok(input_color_code, ","));
    green = atoi(strtok(NULL, ","));
    blue = atoi(strtok(NULL, ","));
    alpha = atoi(strtok(NULL, ","));

    // Convert the RGB values to HSL values
    int hue, saturation, lightness;
    hsl_color_converter(red, green, blue, &hue, &saturation, &lightness);

    // Display the HSL values
    printf("Hue: %d\n", hue);
    printf("Saturation: %d\n", saturation);
    printf("Lightness: %d\n", lightness);

    return 0;
}

void hsl_color_converter(int r, int g, int b, int *h, int *s, int *l)
{
    int max_color, min_color, delta, hue_temp;

    max_color = fmax(r, fmax(g, b));
    min_color = fmin(r, fmin(g, b));

    delta = max_color - min_color;

    if (delta == 0)
    {
        *h = 0;
    }
    else
    {
        hue_temp = 120 * (g - r) / delta;
        *h = hue_temp;
    }

    *s = 255 * delta / max_color;
    *l = 255 - (255 * min_color) / max_color;
}