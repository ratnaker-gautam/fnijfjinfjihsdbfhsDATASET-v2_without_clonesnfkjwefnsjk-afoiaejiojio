//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convert_color(char *color)
{
    char r, g, b, a;
    int i, j, k;

    r = g = b = a = 0;

    // Iterate over the input string to find the RGB values
    for (i = 0; color[i] != '\0'; i++)
    {
        // Check if the character is a number
        if (color[i] >= '0' && color[i] <= '9')
        {
            // Convert the number to an integer
            int number = color[i] - '0';

            // Set the RGB values
            if (r == 0)
            {
                r = number;
            }
            else if (g == 0)
            {
                g = number;
            }
            else if (b == 0)
            {
                b = number;
            }
            else
            {
                a = number;
            }
        }
    }

    // Print the RGB values
    printf("R: %d, G: %d, B: %d, A: %d\n", r, g, b, a);
}

int main()
{
    char *color = "RGB(255, 255, 255, 255)";

    convert_color(color);

    return 0;
}