//Falcon-180B DATASET v1.0 Category: Error handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_SIZE 1024

int main(int argc, char *argv[])
{
    if (argc!= 3)
    {
        fprintf(stderr, "Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    int input_file = open(argv[1], O_RDONLY);
    if (input_file == -1)
    {
        perror("Error opening input file");
        return 2;
    }

    int output_file = open(argv[2], O_WRONLY | O_CREAT, 0644);
    if (output_file == -1)
    {
        perror("Error opening output file");
        close(input_file);
        return 3;
    }

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL)
    {
        size_t line_size = strlen(line);
        if (line_size > 0 && line[line_size - 1] == '\n')
        {
            line[--line_size] = '\0';
        }

        if (line_size == 0)
        {
            continue;
        }

        if (write(output_file, line, line_size)!= line_size)
        {
            perror("Error writing to output file");
            close(input_file);
            close(output_file);
            remove(argv[2]);
            return 4;
        }
    }

    close(input_file);
    close(output_file);

    return 0;
}