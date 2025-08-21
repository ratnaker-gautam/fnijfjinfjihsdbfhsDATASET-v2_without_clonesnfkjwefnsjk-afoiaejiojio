//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int red, green, blue, hue, saturation, value;
    char command;

    printf("Enter command (C/H/S/V): ");
    scanf("%c", &command);

    switch (command)
    {
        case 'C':
            printf("Enter red (0-255): ");
            scanf("%d", &red);
            printf("Enter green (0-255): ");
            scanf("%d", &green);
            printf("Enter blue (0-255): ");
            scanf("%d", &blue);

            hue = (int)round((atan2(green - red, blue - red) * 180.0) / 3.14159);
            saturation = (int)round((127 - (113 * value)) * 100.0) / 100;
            value = (int)round(255 - (255 - value) * 0.4);

            printf("Hue: %d\n", hue);
            printf("Saturation: %d\n", saturation);
            printf("Value: %d\n", value);
            break;

        case 'H':
            printf("Enter hue (0-360): ");
            scanf("%d", &hue);
            printf("Enter saturation (0-100): ");
            scanf("%d", &saturation);
            printf("Enter value (0-255): ");
            scanf("%d", &value);

            red = (int)round((hue * 2.0) / 360.0 + 0.5) * 255;
            green = (int)round(((hue * 2.0) / 360.0 + 0.5) * 255 - 128.0) * 255;
            blue = (int)round(255 - ((hue * 2.0) / 360.0 + 0.5) * 255);

            printf("Red: %d\n", red);
            printf("Green: %d\n", green);
            printf("Blue: %d\n", blue);
            break;

        case 'S':
            printf("Enter saturation (0-100): ");
            scanf("%d", &saturation);
            printf("Enter value (0-255): ");
            scanf("%d", &value);

            red = (int)round((255 - value) * saturation / 100.0);
            green = (int)round((255 - value) * saturation / 100.0);
            blue = (int)round((255 - value) * saturation / 100.0);

            printf("Red: %d\n", red);
            printf("Green: %d\n", green);
            printf("Blue: %d\n", blue);
            break;

        case 'V':
            printf("Enter value (0-255): ");
            scanf("%d", &value);

            red = (int)round(255 - (255 - value) * 0.4);
            green = (int)round(255 - (255 - value) * 0.4);
            blue = (int)round(255 - (255 - value) * 0.4);

            printf("Red: %d\n", red);
            printf("Green: %d\n", green);
            printf("Blue: %d\n", blue);
            break;
    }

    return 0;
}