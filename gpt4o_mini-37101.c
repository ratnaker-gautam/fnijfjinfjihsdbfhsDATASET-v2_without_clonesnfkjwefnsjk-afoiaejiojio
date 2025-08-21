//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50
#define CONTENT_LENGTH 200

typedef struct {
    char name[FILENAME_LENGTH];
    char content[CONTENT_LENGTH];
    int is_open;
} File;

File file_system[MAX_FILES];
int file_count = 0;

void init_files() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_open = 0;
        strcpy(file_system[i].name, "");
        strcpy(file_system[i].content, "");
    }
}

void create_file(const char *name) {
    if (file_count < MAX_FILES) {
        strcpy(file_system[file_count].name, name);
        file_system[file_count].is_open = 0; 
        file_count++;
        printf("File '%s' created successfully.\n", name);
    } else {
        printf("File system is full. Cannot create more files.\n");
    }
}

void open_file(const char *name) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_open = 1;
            printf("File '%s' opened.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void write_file(const char *name, const char *content) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_system[i].name, name) == 0 && file_system[i].is_open) {
            strcpy(file_system[i].content, content);
            printf("Written to file '%s': %s\n", name, content);
            return;
        }
    }
    printf("File '%s' is not open or does not exist.\n", name);
}

void read_file(const char *name) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_system[i].name, name) == 0 && file_system[i].is_open) {
            printf("Reading from file '%s': %s\n", name, file_system[i].content);
            return;
        }
    }
    printf("File '%s' is not open or does not exist.\n", name);
}

void close_file(const char *name) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(file_system[i].name, name) == 0) {
            file_system[i].is_open = 0;
            printf("File '%s' closed.\n", name);
            return;
        }
    }
    printf("File '%s' not found.\n", name);
}

void display_files() {
    printf("\nFile System Status:\n");
    for (int i = 0; i < file_count; i++) {
        printf("File: %s | Status: %s\n", file_system[i].name, 
               file_system[i].is_open ? "Open" : "Closed");
    }
}

int main() {
    init_files();
    
    create_file("example.txt");
    create_file("test.doc");
    
    open_file("example.txt");
    write_file("example.txt", "This is an example file.");
    read_file("example.txt");
    
    close_file("example.txt");
    open_file("test.doc");
    write_file("test.doc", "This is a test document.");
    read_file("test.doc");
    
    display_files();
    
    return 0;
}