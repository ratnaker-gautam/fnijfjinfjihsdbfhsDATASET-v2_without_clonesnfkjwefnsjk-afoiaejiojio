//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 4096

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    int buffer_size = 0;

    // Loop until the user enters a valid input
    while (1)
    {
        printf("Enter a string: ");

        // Get the user input
        char *input = fgets(buffer, MAX_BUFFER_SIZE, stdin);

        // Check if the input is valid
        if (input)
        {
            // Remove newline character from the input
            char *p = strchr(input, '\n');
            if (p)
            {
                *p = '\0';
            }

            // Normalize the input
            char normalized_input[MAX_BUFFER_SIZE] = "";
            int normalized_input_size = 0;
            for (int i = 0; i < buffer_size; i++)
            {
                char character = buffer[i];

                // Convert character to lowercase
                character = tolower(character);

                // Check if character is alphanumeric
                if (isalnum(character))
                {
                    normalized_input[normalized_input_size++] = character;
                }
            }

            // Print the normalized input
            printf("Normalized input: %s\n", normalized_input);

            // Break out of the loop
            break;
        }
        else
        {
            printf("Error: Invalid input.\n");
        }
    }

    return 0;
}