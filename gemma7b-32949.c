//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int state = 0;
    char prevChar = '\0';

    printf("Enter C Syntax code: ");

    // Paranoidly read and parse the input line
    while (1)
    {
        char ch = getchar();

        if (ch == EOF)
        {
            break;
        }

        // Check for suspicious characters
        if (!isalnum(ch) && ch != ' ' && ch != '\n')
        {
            printf("Error: Invalid character. Please try again.\n");
            exit(1);
        }

        // Check for consecutive special characters
        if (prevChar == '{' || prevChar == '}' || prevChar == '(' || prevChar == ')')
        {
            if (ch == '{' || ch == '}' || ch == '(' || ch == ')')
            {
                printf("Error: Consecutive special characters are not allowed. Please try again.\n");
                exit(1);
            }
        }

        buffer[i++] = ch;

        prevChar = ch;

        // Check if the buffer is full
        if (i >= MAX_BUFFER_SIZE - 1)
        {
            printf("Error: Buffer overflow. Please try again.\n");
            exit(1);
        }
    }

    // Print the parsed code
    printf("Your C Syntax code: \n");
    printf("%s", buffer);

    return 0;
}