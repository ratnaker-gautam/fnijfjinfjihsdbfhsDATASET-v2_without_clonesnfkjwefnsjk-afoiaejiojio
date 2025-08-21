//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: excited
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    char *pSyntax, *pToken;
    int i, syntax_error = 0;

    printf("Enter C syntax: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Tokenization
    pSyntax = buffer;
    pToken = strtok(pSyntax, " ");

    // Syntax Analysis
    while (pToken)
    {
        // Check for reserved keywords
        if (strcmp(pToken, "if") == 0 || strcmp(pToken, "else") == 0 || strcmp(pToken, "for") == 0 || strcmp(pToken, "while") == 0)
        {
            // Syntax error
            syntax_error = 1;
            printf("Syntax error: Reserved keyword expected.\n");
        }

        // Check for operators
        else if (strcmp(pToken, "+") == 0 || strcmp(pToken, "-") == 0 || strcmp(pToken, "*") == 0 || strcmp(pToken, "/") == 0)
        {
            // Syntax error
            syntax_error = 1;
            printf("Syntax error: Operator expected.\n");
        }

        // Check for identifiers
        else if (isalpha(pToken[0]))
        {
            // Valid identifier
            printf("Identifier: %s\n", pToken);
        }

        // Check for comments
        else if (pToken[0] == '/' && pToken[1] == '/')
        {
            // Comments ignored
            printf("Comment: %s\n", pToken);
        }

        // Next token
        pToken = strtok(NULL, " ");
    }

    // Print syntax error message if necessary
    if (syntax_error)
    {
        printf("Syntax error: Please try again.\n");
    }

    return 0;
}