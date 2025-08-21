//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    int index = 0;
    int character_count = 0;
    int invalid_character_count = 0;

    printf("Welcome to the Interactive Text Sanitizer!\n");
    printf("Please enter a string: ");

    // Loop to read characters until the user enters a newline character
    while (1)
    {
        char character = getchar();

        // Check if the character is valid
        if (isalpha(character) || isdigit(character) || character == ' ')
        {
            // Add the character to the buffer
            buffer[index++] = character;

            // Increment the character count
            character_count++;
        }
        else
        {
            // Increment the invalid character count
            invalid_character_count++;
        }

        // Check if the user has entered a newline character
        if (character == '\n')
        {
            break;
        }
    }

    // Print the results
    printf("\n");
    printf("You entered a total of %d characters.", character_count);
    printf("\n");
    printf("Of those characters, %d were invalid.", invalid_character_count);
    printf("\n");
    printf("The sanitized string is: ");

    // Print the sanitized string
    for (int i = 0; i < index; i++)
    {
        printf("%c ", buffer[i]);
    }

    printf("\n");

    return 0;
}