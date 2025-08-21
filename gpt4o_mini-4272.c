//GPT-4o-mini DATASET v1.0 Category: Color Code Converter ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A function to convert a hexadecimal color code to RGB
void hexToRgb(const char *hex, int *r, int *g, int *b)
{
    if (hex[0] == '#')
        hex++;

    sscanf(hex, "%2x%2x%2x", r, g, b);
}

// A function to convert RGB to hexadecimal color code
void rgbToHex(int r, int g, int b, char *hex)
{
    sprintf(hex, "#%02x%02x%02x", r, g, b);
}

// A function to analyze the color and provide a brief description
const char *analyzeColor(int r, int g, int b)
{
    if (r == g && g == b)
    {
        return "This is a shade of grey.";
    }
    else if (r > g && r > b)
    {
        return "This color is prominent in red.";
    }
    else if (g > r && g > b)
    {
        return "Green dominates this color.";
    }
    else if (b > r && b > g)
    {
        return "Blue casts its charm over this hue.";
    }
    return "An intriguing blend of colors!";
}

// The main interpreter of the color, akin to the great detective himself
void colorInterpreter()
{
    char choice;
    char hex[7];
    int r, g, b;
    char hexOutput[7];

    printf("Greetings! Welcome to the Color Code Interpreter, inspired by the illustrious Sherlock Holmes.\n");
    printf("Would you like to:\n");
    printf("1. Convert Hex to RGB\n");
    printf("2. Convert RGB to Hex\n");
    printf("3. Exit\n");

    while (1)
    {
        printf("Please enter your choice (1-3): ");
        choice = getchar();
        getchar(); // Consume the newline character
        switch (choice)
        {
        case '1':
            printf("Enter a hex color code (e.g., #ff5733): ");
            fgets(hex, sizeof(hex), stdin);
            hex[strcspn(hex, "\n")] = 0;  // Remove the newline character
            if (strlen(hex) != 7 || hex[0] != '#')
            {
                printf("Invalid hex code format! Please use the format #xxxxxx.\n");
                break;
            }
            hexToRgb(hex, &r, &g, &b);
            printf("RGB Value: (%d, %d, %d)\n", r, g, b);
            printf("%s\n", analyzeColor(r, g, b));
            break;

        case '2':
            printf("Enter RGB values separated by spaces (e.g., 255 87 51): ");
            scanf("%d %d %d", &r, &g, &b);
            getchar(); // Consume the newline character
            if (r < 0 || g < 0 || b < 0 || r > 255 || g > 255 || b > 255)
            {
                printf("Invalid RGB values! Each component must be between 0 and 255.\n");
                break;
            }
            rgbToHex(r, g, b, hexOutput);
            printf("Hexadecimal Color Code: %s\n", hexOutput);
            break;

        case '3':
            printf("Thank you for using the Color Code Interpreter. Until next time!\n");
            exit(0);
            break;

        default:
            printf("Please enter a valid choice (1-3).\n");
            break;
        }
        printf("\n");
    }
}

// The entry point of this curious program
int main(void)
{
    colorInterpreter();
    return 0;
}