//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 100

bool is_input_valid(char* input)
{
    for (int i = 0; i < strlen(input); i++)
    {
        if (!isalnum(input[i]))
        {
            return false;
        }
    }
    return true;
}

void sanitize_input(char* input)
{
    for (int i = 0; i < strlen(input); i++)
    {
        if (!isalnum(input[i]))
        {
            input[i] = '_';
        }
    }
}

int main()
{
    char input[MAX_INPUT_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_INPUT_LENGTH, stdin);

    if (is_input_valid(input))
    {
        printf("Input is valid.\n");
    }
    else
    {
        printf("Input is not valid. Sanitizing...\n");
        sanitize_input(input);
        printf("Sanitized input: %s\n", input);
    }

    return 0;
}