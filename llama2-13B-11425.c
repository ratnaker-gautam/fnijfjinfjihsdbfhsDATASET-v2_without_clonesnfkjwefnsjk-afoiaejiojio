//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_FILE_SIZE 1024

// Function to read a file line by line and print it to the console
void read_file(const char *file_name)
{
    // Open the file in read mode
    FILE *file = fopen(file_name, "r");

    // Check if the file opening was successful
    if (file == NULL)
    {
        perror("Error opening file");
        return;
    }

    // Set the buffer size to read the file line by line
    char buffer[MAX_FILE_SIZE];

    // Read the file line by line
    while (fgets(buffer, MAX_FILE_SIZE, file) != NULL)
    {
        // Print the read line to the console
        printf("%s\n", buffer);
    }

    // Close the file
    fclose(file);
}

// Function to write a file line by line
void write_file(const char *file_name)
{
    // Open the file in write mode
    FILE *file = fopen(file_name, "w");

    // Check if the file opening was successful
    if (file == NULL)
    {
        perror("Error opening file");
        return;
    }

    // Set the buffer size to write the file line by line
    char buffer[MAX_FILE_SIZE];

    // Read the file line by line
    while (fgets(buffer, MAX_FILE_SIZE, stdin) != NULL)
    {
        // Write the read line to the file
        fputs(buffer, file);
    }

    // Close the file
    fclose(file);
}

int main()
{
    // Call the function to read a file line by line and print it to the console
    read_file("example.txt");

    // Call the function to write a file line by line
    write_file("new_file.txt");

    return 0;
}