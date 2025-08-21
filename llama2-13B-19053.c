//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_PATH 256
#define MAX_LINE_LEN 1024

// Structure to store file information
typedef struct {
    char name[MAX_PATH];
    size_t size;
    time_t modified;
} file_info_t;

// Function to read file information
static file_info_t read_file_info(const char *path) {
    struct stat stat_buf;
    char line[MAX_LINE_LEN];

    // Check if the file exists
    if (stat(path, &stat_buf) != 0) {
        perror("Error: File does not exist");
        return (file_info_t) {0, 0, 0};
    }

    // Read file size
    printf("File size: %zu\n", stat_buf.st_size);

    // Read file modified time
    printf("Modified time: %s\n", ctime(&stat_buf.st_mtime));

    // Read file name
    if (fgets(line, MAX_LINE_LEN, stdin) != NULL) {
        // Trim newline character
        line[strcspn(line, "\n")] = '\0';
        // Store file name
        strcpy(line, line);
    }

    return (file_info_t) {.name = line, .size = stat_buf.st_size, .modified = stat_buf.st_mtime};
}

int main(void) {
    // Open file
    FILE *file = fopen("example.txt", "r");

    // Check if file is open successfully
    if (file == NULL) {
        perror("Error: File open failed");
        return 1;
    }

    // Read file information
    file_info_t file_info = read_file_info("example.txt");

    // Print file information
    printf("File name: %s\n", file_info.name);
    printf("File size: %zu\n", file_info.size);
    printf("Modified time: %s\n", ctime(&file_info.modified));

    // Close file
    fclose(file);

    return 0;
}