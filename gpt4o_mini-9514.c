//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char filename[50];
    size_t size;
    int line_count;
    int comment_count;
    int empty_line_count;
} FileMetadata;

void extract_file_metadata(const char* filename, FileMetadata* metadata) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        strcpy(metadata->filename, filename);
        metadata->size = 0;
        metadata->line_count = 0;
        metadata->comment_count = 0;
        metadata->empty_line_count = 0;
        return;
    }

    strcpy(metadata->filename, filename);
    metadata->size = 0;
    metadata->line_count = 0;
    metadata->comment_count = 0;
    metadata->empty_line_count = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        metadata->line_count++;
        metadata->size += strlen(line);

        // Check for empty lines
        if (strlen(line) == 1 || (line[0] == '\n')) {
            metadata->empty_line_count++;
        }

        // Check for comments
        if (strstr(line, "//") != NULL) {
            metadata->comment_count++;
        }
        // Check for multi-line comments (/* */
        if (strstr(line, "/*") != NULL) {
            metadata->comment_count++;
            while (fgets(line, sizeof(line), file) && strstr(line, "*/") == NULL) {
                metadata->comment_count++;
            }
            if (strstr(line, "*/") != NULL) {
                metadata->comment_count++;
            }
        }
    }

    fclose(file);
}

void print_metadata(FileMetadata* metadata) {
    printf("Filename: %s\n", metadata->filename);
    printf("Size: %zu bytes\n", metadata->size);
    printf("Line Count: %d\n", metadata->line_count);
    printf("Comment Count: %d\n", metadata->comment_count);
    printf("Empty Lines: %d\n\n", metadata->empty_line_count);
}

void analyze_directory_files(const char* dir_path) {
    // For simplicity, assuming the files are hardcoded. In a real scenario, we could use "dirent.h"
    const char* files[MAX_FILES] = {
        "main.c",
        "utils.c",
        "analyze.c",
        // Add more file names as needed...
    };

    FileMetadata metadata[MAX_FILES];
    int file_count = 0;

    for (int i = 0; (i < MAX_FILES && files[i] != NULL); i++) {
        extract_file_metadata(files[i], &metadata[file_count]);
        file_count++;
    }

    printf("File Metadata Summary:\n");
    printf("===========================\n");
    for (int i = 0; i < file_count; i++) {
        print_metadata(&metadata[i]);
    }
}

int main() {
    // This directory path is for representation purposes; actual implementation may need dirent.h for directory traversal.
    const char* directory_path = "./source_files";
    analyze_directory_files(directory_path);
    return 0;
}