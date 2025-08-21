//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER 256

int main()
{
    char buffer[MAX_BUFFER];
    char *syntax_error = NULL;

    printf("Enter a C syntax snippet: ");
    fgets(buffer, MAX_BUFFER, stdin);

    // Lexical analysis
    char *token = strtok(buffer, " ");
    while (token)
    {
        // Check for keywords
        if (strcmp(token, "if") == 0 || strcmp(token, "else") == 0 || strcmp(token, "for") == 0)
        {
            printf("Keyword: %s\n", token);
        }
        // Check for identifiers
        else if (isalpha(token[0]))
        {
            printf("Identifier: %s\n", token);
        }
        // Check for operators
        else if (strchr("+-*/%=[](),{}|", token[0]) != NULL)
        {
            printf("Operator: %s\n", token);
        }
        // Check for punctuation
        else
        {
            printf("Punctuation: %s\n", token);
        }

        token = strtok(NULL, " ");
    }

    // Print syntax error if any
    if (syntax_error)
    {
        printf("Syntax error: %s\n", syntax_error);
    }

    return 0;
}