//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define BUFFER_SIZE 1024

int main(int argc, char** argv)
{
    if(argc!= 3)
    {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    int input_fd = open(argv[1], O_RDONLY);
    if(input_fd == -1)
    {
        printf("Error opening input file\n");
        exit(1);
    }

    int output_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if(output_fd == -1)
    {
        printf("Error creating output file\n");
        exit(1);
    }

    char buffer[BUFFER_SIZE];
    int bytes_read = 0;
    int bytes_written = 0;

    while((bytes_read = read(input_fd, buffer, BUFFER_SIZE)) > 0)
    {
        if(write(output_fd, buffer, bytes_read)!= bytes_read)
        {
            printf("Error writing to output file\n");
            exit(1);
        }

        bytes_written += bytes_read;
    }

    printf("Data recovery successful! %d bytes written to output file.\n", bytes_written);

    close(input_fd);
    close(output_fd);
}