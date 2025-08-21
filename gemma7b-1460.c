//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char str[] = "This is a string with a lot of text that needs to be beautified.";

    printf("Original string:\n");
    printf("%s\n", str);

    printf("Beautified string:\n");
    beautify_string(str);
    printf("%s\n", str);

    return 0;
}

void beautify_string(char *str)
{
    char *p = str;
    char *q = str;
    int l = 0;

    // Find the length of the string
    while (*p)
    {
        l++;
        p++;
    }

    // Allocate memory for the beautified string
    char *str_beautified = malloc(l * sizeof(char));

    // Copy the original string to the beautified string
    strcpy(str_beautified, str);

    // Format the beautified string
    p = str_beautified;
    q = str_beautified;
    while (*p)
    {
        if (*p == ' ' && *(p-1) != ' ')
        {
            *q++ = '\n';
        }
        *q++ = *p;
    }

    // Free the memory allocated for the beautified string
    free(str_beautified);

    // Replace the original string with the beautified string
    strcpy(str, str_beautified);
}