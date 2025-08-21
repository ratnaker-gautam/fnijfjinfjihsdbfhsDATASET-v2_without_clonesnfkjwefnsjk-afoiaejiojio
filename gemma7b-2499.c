//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void convert_c_color_code(char *color_code)
{
    char r_str[3], g_str[3], b_str[3], a_str[3];
    int r, g, b, a;

    // Validate the input color code
    if (strlen(color_code) != 7)
    {
        printf("Invalid color code.\n");
        return;
    }

    // Extract the RGB and A values from the color code
    r_str[0] = color_code[1];
    r_str[1] = color_code[2];
    r_str[2] = '\0';

    g_str[0] = color_code[3];
    g_str[1] = color_code[4];
    g_str[2] = '\0';

    b_str[0] = color_code[5];
    b_str[1] = color_code[6];
    b_str[2] = '\0';

    a_str[0] = color_code[7];
    a_str[1] = '\0';

    // Convert the extracted values to integers
    r = atoi(r_str);
    g = atoi(g_str);
    b = atoi(b_str);
    a = atoi(a_str);

    // Print the converted color code
    printf("Red: %d, Green: %d, Blue: %d, Alpha: %d\n", r, g, b, a);
}

int main()
{
    char color_code[8] = "#ff0000";

    convert_c_color_code(color_code);

    return 0;
}