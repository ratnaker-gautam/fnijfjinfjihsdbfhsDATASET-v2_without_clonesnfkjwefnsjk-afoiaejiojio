//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 10

typedef struct Color
{
    int red;
    int green;
    int blue;
} Color;

Color convertColor(char *colorCode)
{
    Color color;
    char *p = colorCode;
    char ch;

    color.red = 0;
    color.green = 0;
    color.blue = 0;

    while (*p)
    {
        ch = *p;

        switch (ch)
        {
            case 'r':
                p++;
                color.red = atoi(p);
                break;
            case 'g':
                p++;
                color.green = atoi(p);
                break;
            case 'b':
                p++;
                color.blue = atoi(p);
                break;
            default:
                break;
        }
    }

    return color;
}

int main()
{
    Color color = convertColor("RGB(255, 0, 0)");
    printf("Red: %d, Green: %d, Blue: %d", color.red, color.green, color.blue);

    return 0;
}