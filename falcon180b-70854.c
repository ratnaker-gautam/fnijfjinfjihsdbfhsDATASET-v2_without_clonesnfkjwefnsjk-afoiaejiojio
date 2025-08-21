//Falcon-180B DATASET v1.0 Category: System administration ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

#define MAX_SIZE 1024

int main(int argc, char *argv[]) {
    int fd, i;
    char buffer[MAX_SIZE];

    // Check if the correct number of arguments are provided
    if (argc!= 3) {
        printf("Usage: %s <filename> <string>\n", argv[0]);
        exit(1);
    }

    // Open the file for reading
    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    // Read the file into a buffer
    int bytes_read = read(fd, buffer, MAX_SIZE);
    if (bytes_read == -1) {
        printf("Error reading from file %s\n", argv[1]);
        exit(1);
    }

    // Close the file
    close(fd);

    // Search for the given string in the buffer
    char *search_string = argv[2];
    char *found_string = strstr(buffer, search_string);

    // Print the line number and line containing the string
    if (found_string!= NULL) {
        printf("The string '%s' was found on line %d:\n%s\n", search_string, 1, found_string);
    } else {
        printf("The string '%s' was not found in the file.\n", search_string);
    }

    return 0;
}