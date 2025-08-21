//Gemma-7B DATASET v1.0 Category: File handling ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "my_file.txt"

int main()
{
    FILE *fp;
    char buffer[1024];
    int read_size, write_size;

    fp = fopen(FILE_NAME, "w");
    if (fp == NULL)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    printf("Enter text to be written to the file: ");
    fgets(buffer, 1024, stdin);

    write_size = fwrite(buffer, 1, strlen(buffer) + 1, fp);
    if (write_size != strlen(buffer) + 1)
    {
        perror("Error writing to file");
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    fp = fopen(FILE_NAME, "r");
    if (fp == NULL)
    {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    read_size = fread(buffer, 1, 1024, fp);
    if (read_size > 0)
    {
        printf("Text read from the file: \n");
        printf("%s", buffer);
    }

    fclose(fp);

    return EXIT_SUCCESS;
}