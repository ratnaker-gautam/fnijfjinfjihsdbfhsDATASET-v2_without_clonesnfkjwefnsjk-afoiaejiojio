//GPT-4o-mini DATASET v1.0 Category: Checksum Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

long calculate_checksum(const char *data)
{
    long checksum = 0;
    while (*data)
    {
        checksum += (unsigned char)(*data);
        data++;
    }
    return checksum;
}

void read_file(const char *filename, char *buffer, size_t buff_size)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL)
    {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    size_t bytes_read = fread(buffer, sizeof(char), buff_size - 1, file);
    buffer[bytes_read] = '\0';  // Null-terminate the buffer
    fclose(file);
}

void display_usage(const char *program_name)
{
    printf("Usage: %s <filename>\n", program_name);
    printf("Calculate the checksum of the contents of a specified file.\n");
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        display_usage(argv[0]);
        return EXIT_FAILURE;
    }

    char buffer[MAX_BUFFER_SIZE];
    read_file(argv[1], buffer, sizeof(buffer));

    long checksum = calculate_checksum(buffer);
    printf("Checksum of file '%s': %ld\n", argv[1], checksum);

    return EXIT_SUCCESS;
}