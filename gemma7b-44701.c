//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[] = "This is a string that needs to be beautified.";

    printf("Original string: %s\n", str);

    // Beautify the string using a custom function
    beautify_string(str);

    printf("Beautified string: %s\n", str);

    return 0;
}

void beautify_string(char *str)
{
    // Uppercase the first letter of the string
    str[0] = str[0] - 32;

    // Add a space after each comma
    char *p = str;
    while ((p = strchr(p, ',')) != NULL)
    {
        p++;
        *p = ' ';
    }

    // Remove all consecutive duplicate characters
    char *q = str;
    char prev = '\0';
    while (*q)
    {
        if (*q != prev)
        {
            prev = *q;
            *q = toupper(*q);
        }
        else
        {
            *q = '\0';
        }
        q++;
    }

    // Add a period at the end of the string
    str[strlen(str) - 1] = '.';
}