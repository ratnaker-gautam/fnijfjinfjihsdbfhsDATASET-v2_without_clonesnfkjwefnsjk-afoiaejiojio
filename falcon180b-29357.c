//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_SANITIZED_LENGTH 2048

int sanitize_input(char* input, char* sanitized_input, int sanitized_input_length)
{
    int i, j;
    char c;

    for (i = 0, j = 0; i < strlen(input); i++)
    {
        c = tolower(input[i]);

        if (isalpha(c) || isdigit(c) || c == '.' || c == '-' || c == '_' || c == '@' || c == '.' || c == '%' || c == '+' || c == '=' || c == '?' || c == '&' || c == '/' || c == '~' || c == '!' || c == '*' || c == '(' || c == ')' || c == ';' || c == ':' || c == '"' || c == '\'' || c == ',')
        {
            sanitized_input[j] = c;
            j++;
        }
        else if (j == sanitized_input_length - 1)
        {
            sanitized_input[j] = '\0';
            return 0;
        }
        else
        {
            sanitized_input[j] = '_';
            j++;
        }
    }

    sanitized_input[j] = '\0';
    return 1;
}

int main()
{
    char input[MAX_INPUT_LENGTH];
    char sanitized_input[MAX_SANITIZED_LENGTH];

    printf("Enter input: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    sanitize_input(input, sanitized_input, MAX_SANITIZED_LENGTH);

    printf("Sanitized input: %s\n", sanitized_input);

    return 0;
}