//Code Llama-13B DATASET v1.0 Category: File handling ; Style: enthusiastic
// A unique C File handling example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    // Declare variables
    int fd;
    char buffer[1024];
    char *file = "example.txt";

    // Open the file for reading
    fd = open(file, O_RDONLY);
    if (fd == -1)
    {
        perror("Error opening file");
        exit(1);
    }

    // Read from the file
    while (read(fd, buffer, 1024) > 0)
    {
        printf("Read %d bytes from file\n", strlen(buffer));
    }

    // Close the file
    close(fd);

    // Open the file for writing
    fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    if (fd == -1)
    {
        perror("Error opening file");
        exit(1);
    }

    // Write to the file
    while (fgets(buffer, 1024, stdin) != NULL)
    {
        write(fd, buffer, strlen(buffer));
    }

    // Close the file
    close(fd);

    return 0;
}