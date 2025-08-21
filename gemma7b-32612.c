//Gemma-7B DATASET v1.0 Category: Checksum Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    char checksum_character;

    printf("Enter text: ");

    // Get the text from the user
    while (1)
    {
        char character = getchar();

        // If the user has entered the end-of-line character, break out of the loop
        if (character == '\n')
            break;

        // Add the character to the buffer
        buffer[buffer_size++] = character;
    }

    // Calculate the checksum character
    checksum_character = CalculateChecksum(buffer, buffer_size);

    // Print the checksum character
    printf("Checksum character: %c", checksum_character);

    return 0;
}

int CalculateChecksum(char *buffer, int buffer_size)
{
    int i = 0;
    int checksum = 0;

    // Iterate over the buffer and add the ASCII value of each character to the checksum
    for (i = 0; i < buffer_size; i++)
    {
        checksum += (int)buffer[i];
    }

    // Return the checksum character
    return (checksum % 256) + 1;
}