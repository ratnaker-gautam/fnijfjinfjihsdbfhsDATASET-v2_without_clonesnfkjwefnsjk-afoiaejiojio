//Gemma-7B DATASET v1.0 Category: File handling ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int main()
{
    // Open a file in read mode
    FILE* file = fopen("my_file.txt", "r");
    if (file == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read the file contents
    char buffer[1024];
    int bytes_read = fread(buffer, 1, 1024, file);
    if (bytes_read == 0)
    {
        perror("Error reading file");
        fclose(file);
        exit(1);
    }

    // Print the file contents
    printf("File contents:\n");
    printf("%s", buffer);

    // Close the file
    fclose(file);

    // Create a new file in write mode
    file = fopen("new_file.txt", "w");
    if (file == NULL)
    {
        perror("Error opening file");
        exit(1);
    }

    // Write the file contents to the new file
    fprintf(file, "This is the new file contents.");

    // Close the file
    fclose(file);

    // Rename the old file
    rename("my_file.txt", "old_file.txt");

    // Print a success message
    printf("File operations complete.\n");

    return 0;
}