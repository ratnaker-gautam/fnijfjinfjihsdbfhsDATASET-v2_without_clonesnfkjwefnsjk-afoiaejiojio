//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int length = 0;

    printf("Welcome, my dear user! Let's beautify some C code!\n\n");

    // Get the source code from the user
    printf("Please paste your C code below: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Remove unnecessary characters and format the code
    length = removeUnnecessaryCharacters(buffer);
    formatCode(buffer, length);

    // Display the beautified code
    printf("Here's your beautified C code:\n\n");
    printf("%s", buffer);

    return 0;
}

int removeUnnecessaryCharacters(char *buffer)
{
    char *p = buffer;
    int length = 0;

    // Remove comments and line numbers
    while (*p)
    {
        if (*p == '/' && *(p + 1) == '/')
        {
            p++;
            while (*p && *p != '\n')
            {
                p++;
            }
        }
        else if (*p >= '0' && *p <= '9')
        {
            p++;
        }
        else
        {
            buffer[length++] = *p;
        }
    }

    return length;
}

void formatCode(char *buffer, int length)
{
    char *p = buffer;
    int indent = 0;

    // Add indentation for blocks
    while (*p)
    {
        if (*p == '{' || *p == '}' || *p == '}')
        {
            indent++;
        }
        else if (*p == '}' || *p == ')')
        {
            indent--;
        }
        buffer[length++] = ' ';
        for (int i = 0; i < indent; i++)
        {
            buffer[length++] = ' ';
        }
    }
}