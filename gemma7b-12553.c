//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char input[256] = "";
    int i = 0;
    int flag = 0;
    int num_valid_chars = 0;

    printf("Enter a string: ");

    // Loop to get the user input
    while (1)
    {
        char ch = getchar();

        // Check if the character is valid
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == ' ')
        {
            input[i] = ch;
            i++;

            // Increment the number of valid characters
            num_valid_chars++;
        }

        // If the user entered a newline character, break out of the loop
        if (ch == '\n')
        {
            break;
        }

        // If the input buffer is full, reset the buffer and flag
        if (i == 255)
        {
            i = 0;
            flag = 1;
        }
    }

    // If the user entered more than the allowed number of characters, flag the input
    if (num_valid_chars > 255)
    {
        flag = 1;
    }

    // If there were any errors, print an error message
    if (flag)
    {
        printf("Error: Invalid input.\n");
    }

    // Otherwise, print the sanitized input
    else
    {
        printf("Sanitized input: %s\n", input);
    }

    return 0;
}