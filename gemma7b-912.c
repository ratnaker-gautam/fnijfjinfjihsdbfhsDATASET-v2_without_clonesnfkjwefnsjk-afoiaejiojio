//Gemma-7B DATASET v1.0 Category: File Encyptor ; Style: portable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_KEY_SIZE 256

void encrypt_file(char *filename, char *key)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    char *buffer = NULL;
    size_t buffer_size = 0;

    // Read the file and allocate memory for the buffer
    read_file(fp, &buffer, &buffer_size);

    // Encrypt the file
    encrypt_buffer(buffer, buffer_size, key);

    // Write the encrypted file
    write_file(filename, buffer);

    // Free the memory allocated for the buffer
    free(buffer);

    fclose(fp);
}

void read_file(FILE *fp, char **buffer, size_t *buffer_size)
{
    *buffer_size = 0;

    // Allocate memory for the buffer
    *buffer = malloc(1);

    // Read the file until the buffer is full or the end of the file is reached
    while (fread(*buffer, 1, 1, fp) == 1)
    {
        *buffer_size += 1;

        // Reallocate the buffer if necessary
        *buffer = realloc(*buffer, *buffer_size * sizeof(char));

        // Append the read data to the buffer
        *buffer = (char *)realloc(*buffer, *buffer_size * sizeof(char));
    }

    // Free the memory allocated for the buffer
    free(*buffer);
}

void encrypt_buffer(char *buffer, size_t buffer_size, char *key)
{
    // Calculate the key length
    int key_length = strlen(key);

    // Iterate over the buffer
    for (int i = 0; i < buffer_size; i++)
    {
        // Calculate the offset
        int offset = (key_length + i) % key_length;

        // Encrypt the character
        buffer[i] ^= key[offset];
    }
}

void write_file(char *filename, char *buffer)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        perror("Error writing file");
        exit(1);
    }

    fwrite(buffer, 1, strlen(buffer), fp);

    fclose(fp);
}

int main()
{
    char *filename = "my_file.txt";
    char *key = "secret";

    encrypt_file(filename, key);

    return 0;
}