//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

// Initialize a buffer for data
char buffer[1024];
// Initialize a counter for the number of bytes
int count = 0;

// Define a function to read data from a file
int read_data(char *filename)
{
    // Open the file in read-only mode
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        // Return -1 if the file could not be opened
        return -1;
    }

    // Read data from the file into the buffer
    count = fread(buffer, 1, sizeof(buffer), fp);

    // Close the file
    fclose(fp);

    // Return the number of bytes read
    return count;
}

// Define a function to write data to a file
int write_data(char *filename)
{
    // Open the file in write-only mode
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        // Return -1 if the file could not be opened
        return -1;
    }

    // Write the data in the buffer to the file
    fwrite(buffer, 1, count, fp);

    // Close the file
    fclose(fp);

    // Return the number of bytes written
    return count;
}

// Define a function to copy data from one file to another
int copy_data(char *filename1, char *filename2)
{
    // Read the data from the first file
    int count1 = read_data(filename1);
    if (count1 == -1)
    {
        // Return -1 if the first file could not be opened
        return -1;
    }

    // Write the data to the second file
    int count2 = write_data(filename2);
    if (count2 == -1)
    {
        // Return -1 if the second file could not be opened
        return -1;
    }

    // Return the number of bytes copied
    return count1;
}

// Define a main function
int main(int argc, char *argv[])
{
    // Check if the number of arguments is correct
    if (argc != 3)
    {
        // Print an error message and exit
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Copy the data from the first file to the second file
    int count = copy_data(argv[1], argv[2]);
    if (count == -1)
    {
        // Print an error message and exit
        fprintf(stderr, "Error: Could not copy data from %s to %s\n", argv[1], argv[2]);
        exit(EXIT_FAILURE);
    }

    // Print the number of bytes copied
    printf("Copied %d bytes from %s to %s\n", count, argv[1], argv[2]);

    // Exit successfully
    exit(EXIT_SUCCESS);
}