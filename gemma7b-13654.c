//Gemma-7B DATASET v1.0 Category: File handling ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void file_handling_example(void)
{
    FILE *fp = NULL;
    char buffer[MAX_BUFFER_SIZE] = "";
    int read_size = 0;
    char search_string[MAX_BUFFER_SIZE] = "Hello, world!";

    // Open a file in read mode
    fp = fopen("example.txt", "r");

    // If file is opened successfully
    if (fp)
    {
        // Read data from the file
        read_size = fread(buffer, 1, MAX_BUFFER_SIZE, fp);

        // Search for a string in the file data
        if (strstr(buffer, search_string) != NULL)
        {
            // Print a message if the string is found
            printf("String found!\n");
        }
        else
        {
            // Print a message if the string is not found
            printf("String not found.\n");
        }

        // Close the file
        fclose(fp);
    }
    else
    {
        // Print an error message if file cannot be opened
        printf("Error opening file.\n");
    }
}

int main()
{
    file_handling_example();

    return 0;
}