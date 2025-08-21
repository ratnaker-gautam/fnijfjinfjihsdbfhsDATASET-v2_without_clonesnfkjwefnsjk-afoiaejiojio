//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: retro
//  A C color code converter in a retro style!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//  Declare our color code database.
static const char *color_codes[] = {
    "black",       "blue",        "green",        "cyan",
    "red",         "magenta",     "brown",        "white",
    "gray",        "dark blue",   "dark green",   "dark cyan",
    "dark red",    "dark magenta", "yellow",       "dark gray",
    "light gray",  "light blue",  "light green",  "light cyan",
    "light red",   "light magenta","light yellow", "bright white"
};

//  Declare our color code lookup table.
static const int color_codes_lookup[] = {
    0,  1,  2,  3,
    4,  5,  6,  7,
    8,  9, 10, 11,
    12, 13, 14, 15,
    16, 17, 18, 19,
    20, 21, 22, 23
};

//  Declare our main function.
int main(void)
{
    //  Declare our variables.
    char input[16];
    int color_code;

    //  Print our welcome message.
    printf("Welcome to the C Color Code Converter!\n");
    printf("Please enter a color code (e.g. black, blue, green, etc.): ");

    //  Get the user's input.
    fgets(input, sizeof(input), stdin);

    //  Remove the newline character from the input.
    input[strcspn(input, "\n")] = '\0';

    //  Convert the input to lowercase.
    for (int i = 0; i < strlen(input); i++)
    {
        input[i] = tolower(input[i]);
    }

    //  Look up the color code.
    for (int i = 0; i < sizeof(color_codes) / sizeof(char *); i++)
    {
        if (strcmp(input, color_codes[i]) == 0)
        {
            color_code = color_codes_lookup[i];
            break;
        }
    }

    //  Print the color code.
    printf("The color code for %s is %d.\n", input, color_code);

    //  Return 0 to indicate success.
    return 0;
}