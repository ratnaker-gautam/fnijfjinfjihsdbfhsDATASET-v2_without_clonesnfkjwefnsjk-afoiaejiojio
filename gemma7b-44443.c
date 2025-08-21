//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];

    // Read the source code from the user
    printf("Enter the source code: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Remove unnecessary characters from the source code
    char *p = buffer;
    char *q = buffer;
    while (*p)
    {
        if ((*p >= 'a' && *p <= 'z') || (*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '_')
        {
            *q = *p;
            q++;
        }
        p++;
    }

    // Format the remaining characters into a beautiful code
    char *r = buffer;
    while (*r)
    {
        if (*r == '{' || *r == '}')
        {
            r++;
            printf("%c ", *r);
            r++;
        }
        else
        {
            printf("%c ", *r);
            r++;
        }
    }

    // Print the beautified code
    printf("\nThe beautified code is:\n\n");
    printf("%s", buffer);

    return 0;
}