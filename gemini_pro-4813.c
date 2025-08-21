//GEMINI-pro DATASET v1.0 Category: Error handling ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

// Helper function to print error messages
void print_error(const char *message)
{
    fprintf(stderr, "Error: %s\n", message);
    perror("Additional error information:");
}

int main(int argc, char **argv)
{
    // Check if the correct number of arguments were provided
    if (argc != 2)
    {
        print_error("Incorrect number of arguments. Usage: my_program filename");
        return EXIT_FAILURE;
    }

    // Open the file specified by the first argument
    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        print_error("Failed to open file");
        return EXIT_FAILURE;
    }

    // Read the contents of the file into a buffer
    char buffer[1024];
    size_t num_bytes_read = fread(buffer, 1, sizeof(buffer), file);
    if (num_bytes_read < 0)
    {
        print_error("Failed to read file");
        fclose(file);
        return EXIT_FAILURE;
    }

    // Close the file
    if (fclose(file) != 0)
    {
        print_error("Failed to close file");
        return EXIT_FAILURE;
    }

    // Check if the file contained any data
    if (num_bytes_read == 0)
    {
        printf("The file is empty\n");
        return EXIT_SUCCESS;
    }

    // Print the contents of the file
    printf("File contents:\n%s\n", buffer);

    return EXIT_SUCCESS;
}