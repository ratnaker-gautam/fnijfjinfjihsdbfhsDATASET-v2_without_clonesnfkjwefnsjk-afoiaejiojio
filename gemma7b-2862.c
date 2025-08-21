//Gemma-7B DATASET v1.0 Category: HTML beautifier ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;

    printf("Enter a C HTML code snippet: ");

    // Get the user input
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Remove the newline character from the end of the input
    buffer[strcspn(buffer, "\n")] = '\0';

    // Beautify the code
    beautify_html(buffer);

    // Print the beautified code
    printf("The beautified code is:\n\n");
    printf("%s", buffer);

    return 0;
}

void beautify_html(char *code)
{
    int i = 0;
    int indent_level = 0;
    char prev_char = '\0';

    // Iterate over the code
    for (i = 0; code[i] != '\0'; i++)
    {
        // Check if the current character is a tag or a closing tag
        if (code[i] == '<' || code[i] == '>')
        {
            // Increment the indent level if it is a opening tag
            if (code[i] == '<')
            {
                indent_level++;
            }

            // Print the character and the indentation
            printf("%*c", indent_level * 2, code[i]);
        }
        // Otherwise, print the character
        else
        {
            printf("%c", code[i]);
        }

        // Store the previous character for the next iteration
        prev_char = code[i];
    }

    // Print a newline character at the end
    printf("\n");
}