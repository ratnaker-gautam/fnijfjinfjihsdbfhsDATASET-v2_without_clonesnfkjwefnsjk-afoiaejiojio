//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Declare a global variable to store the file name
char *filename = "my_file.txt";

// Function to read a line from the file
void read_line(FILE *file) {
    // Declare a buffer to store the line
    char buffer[1024];

    // Read a line from the file
    fgets(buffer, 1024, file);

    // Print the line
    printf("%s\n", buffer);
}

// Function to write a line to the file
void write_line(FILE *file, const char *line) {
    // Write the line to the file
    fputs(line, file);
}

int main() {
    // Open the file in read and write mode
    FILE *file = fopen(filename, "r+");

    // Check if the file exists
    if (file == NULL) {
        printf("Error: File does not exist\n");
        return 1;
    }

    // Read a line from the file
    read_line(file);

    // Write a line to the file
    write_line(file, "This is a new line added by the program");

    // Close the file
    fclose(file);

    // Get the current time and print it
    time_t now = time(NULL);
    printf("Current time: %s\n", ctime(&now));

    return 0;
}