//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Define the color code conversion function
    int color_code_convert(char *color_code)
    {
        // Convert the color code to uppercase
        char upper_color_code[20];
        strcpy(upper_color_code, color_code);
        upper_color_code[0] = toupper(upper_color_code[0]);

        // Check if the color code is valid
        if (strcmp(upper_color_code, "RED") == 0 || strcmp(upper_color_code, "GREEN") == 0 || strcmp(upper_color_code, "BLUE") == 0)
        {
            // Convert the color code to a numeric value
            int color_value = 0;
            if (strcmp(upper_color_code, "RED") == 0)
            {
                color_value = 255;
            }
            else if (strcmp(upper_color_code, "GREEN") == 0)
            {
                color_value = 255;
            }
            else if (strcmp(upper_color_code, "BLUE") == 0)
            {
                color_value = 255;
            }

            // Return the color value
            return color_value;
        }
        else
        {
            // Return -1 for invalid color codes
            return -1;
        }
    }

    // Get the color code from the user
    char color_code[20];
    printf("Enter a color code: ");
    scanf("%s", color_code);

    // Convert the color code to a numeric value
    int color_value = color_code_convert(color_code);

    // Check if the color code was converted successfully
    if (color_value != -1)
    {
        // Print the color value
        printf("The color value is: %d\n", color_value);
    }
    else
    {
        // Print an error message
        printf("Error: Invalid color code.\n");
    }

    return 0;
}