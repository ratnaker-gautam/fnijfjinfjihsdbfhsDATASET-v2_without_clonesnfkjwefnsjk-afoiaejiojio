//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int position = 0;
    int state = 0;
    char keyword[MAX_BUFFER_SIZE];
    char identifier[MAX_BUFFER_SIZE];
    char operator[MAX_BUFFER_SIZE];
    int line_number = 1;

    printf("Enter C code: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Tokenization

    // Loop over the input buffer and identify tokens
    while (buffer[position] != '\0')
    {
        // Keyword identification
        if (state == 0)
        {
            // Check if the character is a letter
            if (buffer[position] >= 'a' && buffer[position] <= 'z')
            {
                // Start building the keyword
                keyword[0] = buffer[position];
                position++;
                state = 1;
            }
        }
        // Identifier identification
        else if (state == 1)
        {
            // Check if the character is a letter or a number
            if (buffer[position] >= 'a' && buffer[position] <= 'z')
            {
                // Continue building the keyword
                keyword[position - 1] = buffer[position];
                position++;
            }
            // Keyword complete, move to the next state
            else
            {
                state = 2;
            }
        }
        // Operator identification
        else if (state == 2)
        {
            // Check if the character is an operator
            if (buffer[position] == '+' || buffer[position] == '-' || buffer[position] == '*' || buffer[position] == '/')
            {
                // Store the operator
                operator[0] = buffer[position];
                position++;
                state = 3;
            }
        }
        // Line number increment
        else if (state == 3)
        {
            line_number++;
            position++;
            state = 0;
        }
    }

    // Print the tokens
    printf("Tokens:\n");
    for (int i = 0; i < line_number; i++)
    {
        printf("Line %d:", i + 1);
        for (int j = 0; keyword[j] != '\0'; j++)
        {
            printf(" %s", keyword[j]);
        }
        printf("\n");
    }

    return 0;
}