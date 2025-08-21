//Gemma-7B DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

int main()
{
    FILE *file_ptr = NULL;
    char buffer[BUFFER_SIZE] = "";
    int read_size = 0;
    int write_size = 0;

    // Open a file in read-write mode
    file_ptr = fopen("my_file.txt", "r+w");

    // Check if the file is open
    if (file_ptr == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read data from the file
    read_size = fread(buffer, 1, BUFFER_SIZE, file_ptr);

    // Check if any data was read
    if (read_size > 0)
    {
        // Print the data
        printf("Data read from the file:\n");
        printf("%s", buffer);
    }

    // Write data to the file
    write_size = fwrite(buffer, 1, read_size, file_ptr);

    // Check if any data was written
    if (write_size > 0)
    {
        // Print the data
        printf("Data written to the file:\n");
        printf("%s", buffer);
    }

    // Close the file
    fclose(file_ptr);

    return 0;
}