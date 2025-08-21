//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    char processed_buffer[MAX_BUFFER_SIZE] = "";

    printf("Enter a string: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Remove leading and trailing whitespaces
    buffer[strcspn(buffer, " \t\n")] = '\0';

    // Convert all uppercase letters to lowercase
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        if (isupper(buffer[i]))
        {
            buffer[i] = tolower(buffer[i]);
        }
    }

    // Strip punctuation and special characters
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        if (!isalnum(buffer[i]))
        {
            buffer[i] = '\0';
        }
    }

    // Remove repeated characters
    int character_count[MAX_BUFFER_SIZE] = {};
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        character_count[buffer[i]]++;
    }
    for (int i = 0; buffer[i] != '\0'; i++)
    {
        if (character_count[buffer[i]] > 1)
        {
            buffer[i] = '\0';
        }
    }

    // Copy the sanitized string to the processed buffer
    strcpy(processed_buffer, buffer);

    // Print the sanitized string
    printf("Sanitized string: %s\n", processed_buffer);

    return 0;
}