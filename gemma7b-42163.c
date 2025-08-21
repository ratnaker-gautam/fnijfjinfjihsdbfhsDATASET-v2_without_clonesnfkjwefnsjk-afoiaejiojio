//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int len = 0;

    printf("Welcome to the immersive text-based game, 'The Great Sanitizer'! You are a detective investigating a mysterious crime.\n");
    printf("Please provide any information you find, one sentence at a time. (Enter 'quit' to exit): ");

    while (1)
    {
        char ch = getchar();

        // Check if the character is a letter or number or space
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == ' ')
        {
            buffer[i] = ch;
            i++;

            // Check if the user has entered the maximum buffer size
            if (i >= MAX_BUFFER_SIZE - 1)
            {
                printf("Error: Input too long. Please try again.\n");
                i = 0;
            }
        }
        else if (ch == '\n')
        {
            buffer[i] = '\0';
            len = i;

            // Analyze the user's input
            printf("You have entered: %s\n", buffer);

            // Reset the buffer and start again
            i = 0;
            printf("Please provide more information or enter 'quit' to exit: ");
        }
        else if (strcmp(buffer, "quit") == 0)
        {
            printf("Thank you for playing, detective. You have cracked the case!\n");
            break;
        }
        else
        {
            printf("Invalid input. Please try again.\n");
            i = 0;
        }
    }

    return 0;
}