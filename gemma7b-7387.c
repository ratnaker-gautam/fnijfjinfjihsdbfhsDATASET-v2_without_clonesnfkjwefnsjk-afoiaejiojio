//Gemma-7B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void file_operations(char *);

int main()
{
    char *filename = "my_file.txt";
    file_operations(filename);
    return 0;
}

void file_operations(char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char buffer[1024];
    int read_bytes = fread(buffer, 1, 1024, fp);
    if (read_bytes == 0)
    {
        printf("File is empty\n");
    } else
    {
        buffer[read_bytes - 1] = '\0';
        printf("File content: %s\n", buffer);
    }

    fclose(fp);
    fp = NULL;

    // Write data to the file
    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error writing to file: %s\n", filename);
        exit(1);
    }

    char new_data[] = "Hello, world!";
    fprintf(fp, "%s", new_data);

    fclose(fp);
    fp = NULL;

    // Append data to the file
    fp = fopen(filename, "a");
    if (fp == NULL)
    {
        printf("Error appending to file: %s\n", filename);
        exit(1);
    }

    fprintf(fp, "\nNew data: %s", new_data);

    fclose(fp);
    fp = NULL;
}