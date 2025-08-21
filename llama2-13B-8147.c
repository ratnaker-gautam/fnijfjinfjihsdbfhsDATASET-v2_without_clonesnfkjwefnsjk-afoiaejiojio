//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_PATH 1024
#define MAX_BUFFER 4096

// Declare a structure to store file information
typedef struct {
    char name[MAX_PATH];
    size_t size;
    time_t mod_time;
} file_info_t;

// Function to read a file and store its information in a structure
file_info_t read_file(const char *path) {
    FILE *file = fopen(path, "r");
    if (!file) {
        perror("Failed to open file");
        return (file_info_t) {0, 0, 0};
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    size_t size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Get the file name and mod time
    char buffer[MAX_BUFFER];
    fgets(buffer, MAX_BUFFER, file);
    char *name = strtok(buffer, "\n");
    time_t mod_time = strtok(NULL, "\n");

    // Create a structure to store the file information
    file_info_t info = {
        .name = name,
        .size = size,
        .mod_time = mod_time
    };

    fclose(file);
    return info;
}

// Function to print the file information
void print_file_info(file_info_t info) {
    printf("File: %s\n", info.name);
    printf("Size: %zu bytes\n", info.size);
    printf("Modified: %s\n", ctime(&info.mod_time));
}

int main() {
    // Read the file information
    file_info_t info = read_file("example.txt");

    // Print the file information
    print_file_info(info);

    return 0;
}