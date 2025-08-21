//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_NAME_LENGTH 20
#define MAX_FILES 10

// Function to create a new file with a random name
void create_file(void)
{
    char name[MAX_NAME_LENGTH];
    int fd;
    struct timespec ts;

    // Generate a random name for the file
    srand(time(NULL));
    for (int i = 0; i < MAX_NAME_LENGTH; i++)
    {
        name[i] = 'a' + (rand() % 26);
    }

    // Create the file with the random name
    fd = open(name, O_RDWR | O_CREAT, 0644);
    if (fd == -1)
    {
        perror("Error creating file");
        return;
    }

    // Set the file's creation time to the current time
    clock_gettime(CLOCK_MONOTONIC, &ts);
    ts.tv_sec = time(NULL);
    utimes(name, &ts);

    // Print a success message
    printf("File created: %s\n", name);
}

// Function to read from a file and print its contents
void read_file(const char *name)
{
    int fd;
    char buffer[1024];

    // Open the file in read mode
    fd = open(name, O_RDONLY, 0644);
    if (fd == -1)
    {
        perror("Error opening file");
        return;
    }

    // Read the file's contents into a buffer
    read(fd, buffer, 1024);

    // Print the file's contents
    printf("File contents: %s\n", buffer);

    // Close the file
    close(fd);
}

// Function to write to a file and print its contents
void write_file(const char *name)
{
    int fd;
    char buffer[1024];

    // Open the file in write mode
    fd = open(name, O_WRONLY | O_TRUNC, 0644);
    if (fd == -1)
    {
        perror("Error opening file");
        return;
    }

    // Print a message to the file
    printf("Writing to file %s...\n", name);

    // Read a line of input from the user
    printf("Enter a line to write to the file: ");
    fgets(buffer, 1024, stdin);

    // Write the line to the file
    write(fd, buffer, strlen(buffer));

    // Print a success message
    printf("Written to file %s\n", name);

    // Close the file
    close(fd);
}

int main(void)
{
    // Create a new file
    create_file();

    // Read from a file
    read_file("example.txt");

    // Write to a file
    write_file("example2.txt");

    return 0;
}