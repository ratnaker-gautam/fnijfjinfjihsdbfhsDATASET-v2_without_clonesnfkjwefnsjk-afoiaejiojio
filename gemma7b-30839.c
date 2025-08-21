//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: brave
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define BUFFER_SIZE 1024

int main()
{
    char buffer[BUFFER_SIZE] = "";
    int i = 0;
    char c;

    // Eat the keyboard like a starving lion
    while ((c = getchar()) != EOF)
    {
        // Is the character a letter?
        if (isalpha(c))
        {
            // Add the character to the buffer
            buffer[i++] = c;

            // If the buffer is full, flush it
            if (i == BUFFER_SIZE - 1)
            {
                flush_buffer(buffer, i);
            }
        }
    }

    // Clean up the remaining characters in the buffer
    flush_buffer(buffer, i);

    // Convert the sanitized buffer to uppercase
    for (i = 0; buffer[i] != '\0'; i++)
    {
        buffer[i] = toupper(buffer[i]);
    }

    // Print the sanitized buffer
    printf("Sanitized buffer: %s\n", buffer);

    return 0;
}

void flush_buffer(char *buffer, int size)
{
    int i;

    for (i = 0; i < size; i++)
    {
        buffer[i] = '\0';
    }
}