//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *p = buffer;

    printf("Enter C code: ");

    // Get the C code from the user
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Remove the newline character from the end of the code
    buffer[strcspn(buffer, "\n")] = '\0';

    // Convert the code into uppercase
    for (p = buffer; *p; p++)
    {
        *p = toupper(*p);
    }

    // Indent the code blocks
    p = buffer;
    while (*p)
    {
        if (*p == '{' || *p == '}' || *p == '}')
        {
            int num_spaces = 0;
            for (char *q = p; q > buffer && *q != '{' && *q != '}' && *q != ')'; q--)
            {
                if (*q == ' ')
                {
                    num_spaces++;
                }
            }

            p += num_spaces;
            printf("  ");
        }
        printf("%c", *p);
    }

    // Print the beautified code
    printf("\n\nThe beautified C code is:\n\n");
    printf("%s", buffer);

    return 0;
}