//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char input_string[1024];
    int i = 0;
    int flag = 0;

    printf("Enter a string: ");
    fgets(input_string, 1024, stdin);

    // Loop through the input string to detect invalid characters
    for (i = 0; input_string[i] != '\0'; i++)
    {
        // Check if the character is a number
        if (input_string[i] >= '0' && input_string[i] <= '9')
        {
            // Flag the character as invalid
            flag = 1;
        }

        // Check if the character is a letter
        else if (input_string[i] >= 'a' && input_string[i] <= 'z')
        {
            // Flag the character as invalid
            flag = 1;
        }

        // Check if the character is a special character
        else if (input_string[i] >= '!' && input_string[i] <= '~')
        {
            // Flag the character as invalid
            flag = 1;
        }
    }

    // If there are any invalid characters in the input string, display an error message
    if (flag)
    {
        printf("Error: Invalid characters detected.\n");
    }

    // Otherwise, print the sanitized input string
    else
    {
        printf("Sanitized input string: %s\n", input_string);
    }

    return 0;
}