//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FILE_NAME_LENGTH 256
#define MAX_DIRECTORIES 100
#define MAX_DIRECTORY_LENGTH 256
#define MAX_FILE_COUNT 1000

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char path[MAX_DIRECTORY_LENGTH];
    int is_file;
} file_info;

typedef struct {
    char directory[MAX_DIRECTORY_LENGTH];
    int is_directory;
} directory_info;

file_info files[MAX_FILE_COUNT];
int file_count = 0;

directory_info directories[MAX_DIRECTORIES];
int directory_count = 0;

void add_file(char* name, char* path, int is_file) {
    if (file_count >= MAX_FILE_COUNT) {
        printf("Error: Too many files.\n");
        return;
    }

    strcpy(files[file_count].name, name);
    strcpy(files[file_count].path, path);
    files[file_count].is_file = is_file;

    file_count++;
}

void add_directory(char* directory, int is_directory) {
    if (directory_count >= MAX_DIRECTORIES) {
        printf("Error: Too many directories.\n");
        return;
    }

    strcpy(directories[directory_count].directory, directory);
    directories[directory_count].is_directory = is_directory;

    directory_count++;
}

void print_files() {
    printf("Files:\n");
    for (int i = 0; i < file_count; i++) {
        printf("%s (%s)\n", files[i].name, files[i].path);
    }
}

void print_directories() {
    printf("Directories:\n");
    for (int i = 0; i < directory_count; i++) {
        printf("%s\n", directories[i].directory);
    }
}

int main() {
    // Initialize variables
    file_count = 0;
    directory_count = 0;

    // Add files and directories
    add_file("Romeo.txt", "/home/Romeo", 1);
    add_file("Juliet.txt", "/home/Juliet", 1);
    add_directory("/home/Romeo", 1);
    add_directory("/home/Juliet", 1);

    // Print files and directories
    print_files();
    print_directories();

    return 0;
}