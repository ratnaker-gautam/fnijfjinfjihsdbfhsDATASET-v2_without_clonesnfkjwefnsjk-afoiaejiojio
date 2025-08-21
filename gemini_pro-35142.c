//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024
#define ENCRYPTION_KEY "my_secret_key"

void encrypt_file(FILE *input_file, FILE *output_file)
{
    char buffer[MAX_FILE_SIZE];
    size_t bytes_read;

    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, input_file)) > 0)
    {
        for (size_t i = 0; i < bytes_read; i++)
        {
            buffer[i] ^= ENCRYPTION_KEY[i % strlen(ENCRYPTION_KEY)];
        }

        fwrite(buffer, 1, bytes_read, output_file);
    }
}

int main(int argc, char **argv)
{
    if (argc < 3)
    {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "rb");
    if (input_file == NULL)
    {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "wb");
    if (output_file == NULL)
    {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    encrypt_file(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    return EXIT_SUCCESS;
}