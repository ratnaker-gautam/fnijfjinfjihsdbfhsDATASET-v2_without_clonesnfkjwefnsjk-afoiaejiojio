//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50
#define MAX_FILE_SIZE 1000

typedef struct {
    char name[MAX_FILE_NAME];
    int size;
    char content[MAX_FILE_SIZE];
} File;

char file_system[MAX_FILES][MAX_FILE_NAME + MAX_FILE_SIZE];
int num_files = 0;

void initialize_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        strcpy(file_system[i], "");
        num_files = 0;
    }
}

int create_file(char* name, int size) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(file_system[i], name) == 0) {
            return -1; // File already exists
        }
    }

    strcpy(file_system[num_files], name);
    num_files++;

    return num_files - 1; // Return index of new file
}

int read_file(int index, char* buffer, int max_size) {
    if (index >= num_files || index < 0) {
        return -1; // Invalid file index
    }

    int file_size = strlen(file_system[index]);
    if (max_size < file_size) {
        return -2; // Buffer too small
    }

    strcpy(buffer, file_system[index]);

    return file_size;
}

int write_file(int index, char* buffer, int size) {
    if (index >= num_files || index < 0) {
        return -1; // Invalid file index
    }

    int file_size = strlen(file_system[index]);
    if (file_size + size > MAX_FILE_SIZE) {
        return -2; // File too large
    }

    strcat(file_system[index], buffer);
    return 0; // Success
}

int delete_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(file_system[i], name) == 0) {
            strcpy(file_system[i], "");
            num_files--;
            return 0; // Success
        }
    }

    return -1; // File not found
}

int main() {
    initialize_file_system();

    int index = create_file("test.txt", 10);
    if (index >= 0) {
        char buffer[MAX_FILE_SIZE];
        int size = read_file(index, buffer, MAX_FILE_SIZE);
        printf("File content: %s\n", buffer);

        char new_content[MAX_FILE_SIZE];
        strcpy(new_content, "Hello, world!");
        write_file(index, new_content, strlen(new_content));

        size = read_file(index, buffer, MAX_FILE_SIZE);
        printf("Updated file content: %s\n", buffer);

        delete_file("test.txt");
    }

    return 0;
}