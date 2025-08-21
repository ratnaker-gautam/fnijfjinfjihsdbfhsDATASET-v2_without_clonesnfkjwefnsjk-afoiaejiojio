//Gemma-7B DATASET v1.0 Category: File handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024

int main()
{
    FILE *fp;
    char filename[] = "my_file.txt";
    int file_size = 0;
    char *buffer = NULL;

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error opening file: %s", filename);
        exit(1);
    }

    // Get the file size
    fseek(fp, 0L, SEEK_END);
    file_size = ftell(fp);
    rewind(fp);

    // Allocate memory for the buffer
    buffer = (char *)malloc(file_size);
    if (buffer == NULL)
    {
        printf("Error allocating memory: %s", filename);
        fclose(fp);
        exit(1);
    }

    // Read the file contents into the buffer
    fread(buffer, file_size, 1, fp);

    // Print the file contents
    printf("File contents: \n");
    printf("%s", buffer);

    // Free the memory
    free(buffer);

    // Close the file
    fclose(fp);

    return 0;
}