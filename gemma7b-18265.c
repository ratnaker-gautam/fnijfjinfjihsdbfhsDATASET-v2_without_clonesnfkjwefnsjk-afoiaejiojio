//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int is_valid_input = 0;

    printf("Enter a string: ");

    // Loop to read characters until the user enters a newline character
    while (1)
    {
        char character = getchar();

        // Check if the character is a newline character
        if (character == '\n')
        {
            break;
        }

        // Convert the character to lowercase and check if it is a letter
        character = tolower(character);
        if (isalpha(character))
        {
            // Add the character to the buffer
            buffer[i] = character;
            i++;
        }
    }

    // Check if the input is valid
    if (i > 0)
    {
        is_valid_input = 1;
    }

    // Print the sanitized input
    if (is_valid_input)
    {
        printf("Sanitized input: ");
        for (i = 0; i < i; i++)
        {
            printf("%c ", buffer[i]);
        }
        printf("\n");
    }
    else
    {
        printf("Invalid input.\n");
    }

    return 0;
}