//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main()
{
    char str[] = "This is a string to be beautified.";
    int len = strlen(str);

    // Allocate memory for the beautified string
    char *beautified_str = malloc(len + 1);

    // Beautify the string
    beautify(str, beautified_str);

    // Print the beautified string
    printf("%s\n", beautified_str);

    // Free the memory allocated for the beautified string
    free(beautified_str);

    return 0;
}

void beautify(char *str, char *beautified_str)
{
    int i = 0;
    int j = 0;
    int len = strlen(str);

    // Iterate over the original string
    for (i = 0; i < len; i++)
    {
        // If the character is a letter, capitalize it
        if (str[i] >= 'a' && str[i] <= 'z')
        {
            beautified_str[j] = str[i] - 32;
            j++;
        }
        // Otherwise, copy the character
        else
        {
            beautified_str[j] = str[i];
            j++;
        }
    }

    // Null terminate the beautified string
    beautified_str[j] = '\0';
}