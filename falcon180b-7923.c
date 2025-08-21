//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/sendfile.h>

#define BUFFER_SIZE 1024

void print_usage(char* app_name)
{
    fprintf(stderr, "Usage: %s <source_file> <destination_file>\n", app_name);
}

int main(int argc, char* argv[])
{
    if (argc!= 3)
    {
        print_usage(argv[0]);
        return 1;
    }

    int source_file = open(argv[1], O_RDONLY);
    if (source_file == -1)
    {
        perror("Error opening source file");
        return 1;
    }

    struct stat source_stat;
    if (fstat(source_file, &source_stat) == -1)
    {
        perror("Error getting source file status");
        return 1;
    }

    int destination_file = open(argv[2], O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (destination_file == -1)
    {
        perror("Error opening destination file");
        return 1;
    }

    char* buffer = malloc(BUFFER_SIZE);
    if (buffer == NULL)
    {
        perror("Error allocating memory for buffer");
        return 1;
    }

    ssize_t bytes_read = 0;
    ssize_t bytes_written = 0;

    while ((bytes_read = read(source_file, buffer, BUFFER_SIZE)) > 0)
    {
        if (write(destination_file, buffer, bytes_read)!= bytes_read)
        {
            perror("Error writing to destination file");
            return 1;
        }

        bytes_written += bytes_read;
    }

    if (bytes_read == -1)
    {
        perror("Error reading from source file");
        return 1;
    }

    close(source_file);
    close(destination_file);

    printf("Recovery complete. %ld bytes written to destination file.\n", bytes_written);

    return 0;
}