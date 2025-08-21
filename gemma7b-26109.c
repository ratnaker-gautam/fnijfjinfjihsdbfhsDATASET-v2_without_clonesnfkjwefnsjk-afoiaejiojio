//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 4096

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int i, j, k, l, n, compressed_size, original_size;

    // Read original text
    printf("Enter text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Calculate original size
    original_size = strlen(buffer) + 1;

    // Compress text
    k = 0;
    l = 0;
    for (i = 0; i < original_size; i++)
    {
        int character_count = 0;
        for (j = i; j < original_size && buffer[j] == buffer[i]; j++)
        {
            character_count++;
        }

        if (character_count > 1)
        {
            buffer[k] = buffer[i] + 32;
            k++;
            buffer[k] = character_count - 1;
            k++;
        }
        else
        {
            buffer[k] = buffer[i];
            k++;
        }
    }

    // Calculate compressed size
    compressed_size = k - original_size + 1;

    // Print compressed text
    printf("Compressed text: ");
    for (i = 0; i < compressed_size; i++)
    {
        printf("%c ", buffer[i]);
    }

    printf("\n");

    // Print original size and compressed size
    printf("Original size: %d\n", original_size);
    printf("Compressed size: %d\n", compressed_size);

    return 0;
}