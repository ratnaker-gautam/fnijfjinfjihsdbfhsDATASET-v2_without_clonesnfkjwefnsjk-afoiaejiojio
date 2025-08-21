//Gemma-7B DATASET v1.0 Category: File handling ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    // Define file name
    char filename[] = "my_file.txt";

    // Open file in read-write mode
    FILE *fp = fopen(filename, "r+w");

    // Check if file is open
    if (fp == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read file contents
    char buffer[1024];
    int read_bytes = fread(buffer, 1, 1024, fp);

    // Check if file was read successfully
    if (read_bytes == -1)
    {
        perror("Error reading file");
        fclose(fp);
        exit(1);
    }

    // Print file contents
    printf("%s", buffer);

    // Write to file
    char new_data[] = "This is new data";
    int write_bytes = fwrite(new_data, 1, strlen(new_data), fp);

    // Check if file was written successfully
    if (write_bytes == -1)
    {
        perror("Error writing to file");
        fclose(fp);
        exit(1);
    }

    // Close file
    fclose(fp);

    return 0;
}