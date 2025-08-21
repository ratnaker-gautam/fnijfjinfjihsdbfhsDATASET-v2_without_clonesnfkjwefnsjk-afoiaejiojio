//Falcon-180B DATASET v1.0 Category: System administration ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

// Function to read a file into a buffer
void read_file(char* filename, char* buffer) {
    int fd = open(filename, O_RDONLY);
    if (fd == -1) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    int bytes_read = read(fd, buffer, 1024);
    if (bytes_read == -1) {
        printf("Error reading from file %s\n", filename);
        exit(1);
    }
    close(fd);
}

// Function to write a buffer to a file
void write_file(char* filename, char* buffer) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        printf("Error opening file %s for writing\n", filename);
        exit(1);
    }
    int bytes_written = write(fd, buffer, strlen(buffer));
    if (bytes_written == -1) {
        printf("Error writing to file %s\n", filename);
        exit(1);
    }
    close(fd);
}

// Function to execute a shell command and return its output
char* execute_command(char* command) {
    char* output = NULL;
    FILE* pipe = popen(command, "r");
    if (pipe!= NULL) {
        while (fgets(output, 1024, pipe)!= NULL) {
            strcat(output, "\n");
        }
        pclose(pipe);
    }
    return output;
}

int main() {
    char input[1024];
    char buffer[1024];
    char* output = NULL;

    // Prompt the user for a command
    printf("Enter a command: ");
    fgets(input, 1024, stdin);

    // Remove the newline character from the input
    input[strcspn(input, "\n")] = '\0';

    // Read the input file
    read_file("input.txt", buffer);

    // Execute the command with input file as input
    output = execute_command(input);

    // Write the output to an output file
    write_file("output.txt", output);

    printf("Command executed successfully.\n");

    return 0;
}