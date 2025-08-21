//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <dirent.h>
#include <unistd.h>

#define MAX_NAME_LEN 256
#define MAX_FILE_LEN 1024

void handle_files(const char* dir_path);
void read_file(const char* file_path);
void write_file(const char* file_path, const char* contents);
void delete_file(const char* file_path);

int main(void) {
    char dir_path[1024];
    char file_path[1024];
    char contents[1024];

    // Example 1: Read a file
    read_file("example1.txt");

    // Example 2: Write to a file
    write_file("example2.txt", "Hello, world!");

    // Example 3: Delete a file
    delete_file("example3.txt");

    return 0;
}

void handle_files(const char* dir_path) {
    DIR* dir;
    struct dirent* entry;

    // Open the directory
    dir = opendir(dir_path);
    if (dir == NULL) {
        perror("Failed to open directory");
        return;
    }

    // Loop through the entries in the directory
    while ((entry = readdir(dir)) != NULL) {
        // Check if the entry is a directory or a file
        if (entry->d_type == DT_REG) {
            // Handle the file
            handle_files(entry->d_name);
        } else if (entry->d_type == DT_DIR) {
            // Recursively handle the directory
            handle_files(entry->d_name);
        }
    }

    // Close the directory
    closedir(dir);
}

void read_file(const char* file_path) {
    FILE* file;
    char line[1024];

    // Open the file
    file = fopen(file_path, "r");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }

    // Read the contents of the file
    while (fgets(line, sizeof(line), file) != NULL) {
        printf("%s\n", line);
    }

    // Close the file
    fclose(file);
}

void write_file(const char* file_path, const char* contents) {
    FILE* file;

    // Open the file
    file = fopen(file_path, "w");
    if (file == NULL) {
        perror("Failed to open file");
        return;
    }

    // Write the contents of the file
    fprintf(file, "%s", contents);

    // Close the file
    fclose(file);
}

void delete_file(const char* file_path) {
    remove(file_path);
}