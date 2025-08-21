//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: visionary
#include <stdio.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 256

char sanitize_user_input(char *buffer)
{
    char *start = buffer;
    char *end = buffer + MAX_BUFFER_SIZE;

    // Strip leading and trailing whitespace
    while (start < end && isspace(*start))
    {
        start++;
    }

    // Convert remaining characters to lowercase and remove non-alphanumeric characters
    while (start < end && isalnum(*start))
    {
        *start = tolower(*start);
        start++;
    }

    // Return the sanitized input
    return start - buffer;
}

int main()
{
    char buffer[MAX_BUFFER_SIZE] = "";
    int length = 0;

    // Get user input
    printf("Enter your text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Sanitize the input
    length = sanitize_user_input(buffer);

    // Print the sanitized input
    printf("Sanitized input: ");
    for (int i = 0; i < length; i++)
    {
        printf("%c ", buffer[i]);
    }

    printf("\n");

    return 0;
}