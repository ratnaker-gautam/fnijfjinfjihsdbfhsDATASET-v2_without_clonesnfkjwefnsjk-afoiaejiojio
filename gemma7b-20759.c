//Gemma-7B DATASET v1.0 Category: File handling ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
    FILE *fp;
    char buffer[MAX_BUFFER_SIZE];
    int read_size, write_size;

    fp = fopen("my_file.txt", "w");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Write data to the file
    write_size = fprintf(fp, "Hello, world!");
    if (write_size < 0)
    {
        perror("Error writing to file");
        exit(1);
    }

    fclose(fp);

    // Read data from the file
    fp = fopen("my_file.txt", "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    read_size = fread(buffer, MAX_BUFFER_SIZE, 1, fp);
    if (read_size < 0)
    {
        perror("Error reading from file");
        exit(1);
    }

    // Print the data
    printf("%s", buffer);

    fclose(fp);

    return 0;
}