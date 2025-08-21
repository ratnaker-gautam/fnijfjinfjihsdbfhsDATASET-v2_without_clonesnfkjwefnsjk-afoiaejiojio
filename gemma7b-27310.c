//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: funny
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i = 0;
    int compressed_size = 0;

    printf("Enter text: ");

    // Loop until the user enters a newline character
    while (buffer[i] != '\n')
    {
        buffer[i] = getchar();
        i++;
    }

    // Compress the text
    for (i = 0; buffer[i] != '\0'; i++)
    {
        int character_frequency = 0;

        // Count the frequency of each character
        for (int j = 0; buffer[j] != '\0'; j++)
        {
            if (buffer[j] == buffer[i])
            {
                character_frequency++;
            }
        }

        // If the character frequency is greater than 1, replace the character with its frequency
        if (character_frequency > 1)
        {
            buffer[i] = character_frequency - 1 + 'a';
            compressed_size++;
        }
        else
        {
            compressed_size++;
        }
    }

    // Print the compressed text
    printf("Compressed text: ");

    for (i = 0; buffer[i] != '\0'; i++)
    {
        printf("%c", buffer[i]);
    }

    printf("\n");

    // Print the number of characters compressed
    printf("Number of characters compressed: %d", compressed_size - i);

    return 0;
}