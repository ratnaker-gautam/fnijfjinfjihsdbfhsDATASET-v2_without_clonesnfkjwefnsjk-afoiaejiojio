//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 1024

int main(int argc, char *argv[])
{
    char input[MAX_INPUT_LEN];
    int i, j, k;

    // Get user input
    printf("Enter a string: ");
    fgets(input, MAX_INPUT_LEN, stdin);

    // Sanitize the input
    for (i = 0; i < strlen(input); i++)
    {
        // Check for invalid characters
        if (!isalnum(input[i]) && input[i] != ' ' && input[i] != '\n')
        {
            // Replace invalid characters with a space
            input[i] = ' ';
        }
    }

    // Remove leading and trailing whitespace
    i = 0;
    while (input[i] == ' ')
    {
        i++;
    }
    j = strlen(input) - 1;
    while (j >= 0 && input[j] == ' ')
    {
        j--;
    }
    if (i > 0 || j < strlen(input) - 1)
    {
        input[j + 1] = '\0';
        memmove(input, input + i, j - i + 1);
    }

    // Remove duplicate spaces
    i = 0;
    j = 0;
    while (input[i] != '\0')
    {
        if (input[i] != ' ' || input[i - 1] != ' ')
        {
            input[j] = input[i];
            j++;
        }
        i++;
    }
    input[j] = '\0';

    // Convert to lowercase
    for (i = 0; i < strlen(input); i++)
    {
        input[i] = tolower(input[i]);
    }

    // Print the sanitized input
    printf("Sanitized input: %s\n", input);

    return 0;
}