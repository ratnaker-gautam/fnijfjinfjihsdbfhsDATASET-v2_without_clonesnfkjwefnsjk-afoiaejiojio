//Gemma-7B DATASET v1.0 Category: Checksum Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    char buffer[MAX_BUFFER_SIZE];
    int buffer_size = 0;
    char checksum_key[MAX_BUFFER_SIZE];
    int checksum_key_size = 0;

    printf("Enter text: ");

    // Get text from the user
    while (1)
    {
        char ch = getchar();

        if (ch == '\n')
        {
            break;
        }

        if (buffer_size >= MAX_BUFFER_SIZE)
        {
            printf("Error: buffer size exceeded.\n");
            exit(1);
        }

        buffer[buffer_size++] = ch;
    }

    // Calculate checksum
    checksum_key_size = calculate_checksum(buffer, buffer_size, checksum_key);

    // Print checksum
    printf("Checksum key: ");

    for (int i = 0; i < checksum_key_size; i++)
    {
        printf("%c ", checksum_key[i]);
    }

    printf("\n");

    return 0;
}

int calculate_checksum(char *buffer, int buffer_size, char *checksum_key)
{
    int checksum_key_size = 0;
    int i;

    for (i = 0; i < buffer_size; i++)
    {
        checksum_key[checksum_key_size++] = buffer[i] ^ 0x1F;
    }

    return checksum_key_size;
}