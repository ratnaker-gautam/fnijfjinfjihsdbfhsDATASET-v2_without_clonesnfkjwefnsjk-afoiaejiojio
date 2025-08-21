//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void colorCodeConverter(char *colorCode)
{
    char red[3], green[3], blue[3], alpha[3];
    int i = 0;

    // Extract the red, green, blue, and alpha values from the color code
    for (i = 0; colorCode[i] != ';'; i++)
    {
        switch (colorCode[i])
        {
            case 'r':
                red[0] = colorCode[i + 1];
                red[1] = colorCode[i + 2];
                red[2] = colorCode[i + 3];
                break;
            case 'g':
                green[0] = colorCode[i + 1];
                green[1] = colorCode[i + 2];
                green[2] = colorCode[i + 3];
                break;
            case 'b':
                blue[0] = colorCode[i + 1];
                blue[1] = colorCode[i + 2];
                blue[2] = colorCode[i + 3];
                break;
            case 'a':
                alpha[0] = colorCode[i + 1];
                alpha[1] = colorCode[i + 2];
                alpha[2] = colorCode[i + 3];
                break;
            default:
                break;
        }
    }

    // Print the extracted values
    printf("Red: (%s)\n", red);
    printf("Green: (%s)\n", green);
    printf("Blue: (%s)\n", blue);
    printf("Alpha: (%s)\n", alpha);
}

int main()
{
    char colorCode[] = "rgb:255,0,0;a:50";
    colorCodeConverter(colorCode);

    return 0;
}