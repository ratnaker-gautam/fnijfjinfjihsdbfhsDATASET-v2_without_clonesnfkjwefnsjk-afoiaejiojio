//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char* token;
    char* syntax_error;
    int line_number = 1;

    printf("Welcome to the C Syntax Parser!\n");

    // Get the source code from the user
    printf("Please paste your C code below: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Tokenize the source code
    token = strtok(buffer, " ");

    // Iterate over the tokens and check for syntax errors
    while (token)
    {
        // Check for reserved keywords
        if (strcmp(token, "if") == 0 || strcmp(token, "else") == 0 || strcmp(token, "for") == 0 || strcmp(token, "while") == 0)
        {
            syntax_error = "Syntax error: reserved keyword used incorrectly.";
            goto error;
        }

        // Check for proper punctuation
        if (token[0] == '}' || token[0] == ']' || token[0] == ')')
        {
            syntax_error = "Syntax error: missing punctuation.";
            goto error;
        }

        // Increment the line number if necessary
        if (token[0] == '{')
        {
            line_number++;
        }

        token = strtok(NULL, " ");
    }

    // Print a success message
    printf("Your C code has been parsed successfully!\n");

    return 0;

error:
    // Print an error message
    printf("Error: %s\n", syntax_error);

    return 1;
}