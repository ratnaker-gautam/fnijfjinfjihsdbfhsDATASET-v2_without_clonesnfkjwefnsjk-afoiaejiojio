//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int valid_input = 0;

    printf("Enter a string: ");

    // Get the user input
    while (1)
    {
        char ch = getchar();

        // Check if the user has entered enough characters
        if (i == MAX_BUFFER_SIZE - 1)
        {
            printf("Error: Input exceeds maximum buffer size.\n");
            break;
        }

        // Check if the character is valid
        if (isalnum(ch) || ch == '_')
        {
            buffer[i] = ch;
            i++;
            valid_input = 1;
        }
        else
        {
            printf("Error: Invalid character.\n");
            break;
        }
    }

    // Check if the user entered valid input
    if (valid_input)
    {
        // Print the sanitized input
        printf("Sanitized input: ");
        for (i = 0; i < i; i++)
        {
            printf("%c ", buffer[i]);
        }

        printf("\n");
    }
    else
    {
        printf("Error: Invalid input.\n");
    }

    return 0;
}