//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LEN 255

int main()
{
    char input[MAX_INPUT_LEN];
    int i, input_len, valid = 0;

    printf("Enter your name: ");
    fgets(input, MAX_INPUT_LEN, stdin);

    // Remove trailing newline character
    input_len = strlen(input);
    if (input_len > 0 && input[input_len - 1] == '\n')
    {
        input[input_len - 1] = '\0';
    }

    // Normalize input to uppercase
    for (i = 0; i < input_len; i++)
    {
        input[i] = toupper(input[i]);
    }

    // Validate input length
    if (strlen(input) < 3)
    {
        valid = 1;
    }

    // Check for special characters
    for (i = 0; i < input_len; i++)
    {
        if (!isalnum(input[i]))
        {
            valid = 1;
        }
    }

    // Print validation result
    if (valid)
    {
        printf("Invalid input. Please try again.\n");
    }
    else
    {
        printf("Welcome, %s! Let's play!\n", input);
    }

    return 0;
}