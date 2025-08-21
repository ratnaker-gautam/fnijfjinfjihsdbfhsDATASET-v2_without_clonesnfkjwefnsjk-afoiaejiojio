//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char *pBuffer = NULL;
    int i = 0;
    int isStringValid = 0;

    printf("Enter a string: ");

    // Dynamically allocate memory for the user's input
    pBuffer = malloc(MAX_BUFFER_SIZE);

    // Get the user's input
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Strip the newline character from the end of the user's input
    buffer[strcspn(buffer, "\n")] = '\0';

    // Check if the user's input is valid
    isStringValid = validateInput(buffer);

    // If the user's input is valid, print a confirmation message
    if (isStringValid)
    {
        printf("Your input is valid.\n");
    }
    else
    {
        printf("Your input is not valid. Please try again.\n");
    }

    // Free the memory allocated for the user's input
    free(pBuffer);

    return 0;
}

int validateInput(char *buffer)
{
    // Check if the input is too long
    if (strlen(buffer) > MAX_BUFFER_SIZE - 1)
    {
        return 0;
    }

    // Check if the input contains any special characters
    for (int i = 0; i < strlen(buffer); i++)
    {
        if (buffer[i] < 32 || buffer[i] > 126)
        {
            return 0;
        }
    }

    // Check if the input contains any numbers
    for (int i = 0; i < strlen(buffer); i++)
    {
        if (buffer[i] >= '0' && buffer[i] <= '9')
        {
            return 0;
        }
    }

    // Check if the input contains any punctuation marks
    for (int i = 0; i < strlen(buffer); i++)
    {
        if (buffer[i] >= '.' && buffer[i] <= '/')
        {
            return 0;
        }
    }

    // If the input meets all of the above criteria, return 1
    return 1;
}