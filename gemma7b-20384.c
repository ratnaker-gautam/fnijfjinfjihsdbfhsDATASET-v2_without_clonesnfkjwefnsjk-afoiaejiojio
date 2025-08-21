//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: optimized
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char input[MAX_BUFFER_SIZE] = "";

    printf("Enter a C code snippet: ");
    fgets(input, MAX_BUFFER_SIZE, stdin);

    // Remove trailing newline character
    input[strcspn(input, "\n")] = '\0';

    // Convert input into uppercase
    for (int i = 0; input[i] != '\0'; i++)
    {
        input[i] = toupper(input[i]);
    }

    // Indent lines starting with keywords
    int lineNumber = 1;
    for (int i = 0; input[i] != '\0'; i++)
    {
        if (input[i] == '{' || input[i] == '}' || input[i] == '}' ||
            input[i] == '}' || input[i] == '}' || input[i] == '}' ||
            input[i] == '}' || input[i] == '}')
        {
            lineNumber++;
        }

        if (lineNumber > 1 && input[i] != '{' && input[i] != '}' && input[i] != ';')
        {
            int indent = 0;
            for (int j = 0; input[j] != '{' && j < i; j++)
            {
                if (input[j] == ' ')
                {
                    indent++;
                }
            }

            for (int j = 0; j < indent; j++)
            {
                buffer[j] = ' ';
            }

            strcat(buffer, input + i);
            strcat(buffer, "\n");
        }
        else
        {
            strcat(buffer, input + i);
            strcat(buffer, "\n");
        }
    }

    printf("Beautified C code:\n\n");
    printf("%s", buffer);

    return 0;
}