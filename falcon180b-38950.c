//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_CONTENT_LENGTH];
    int file_size;
} File;

void create_file(File* file_system, int num_files, char* file_names[], char* file_contents[], int file_sizes[]) {
    for (int i = 0; i < num_files; i++) {
        strcpy(file_system[i].file_name, file_names[i]);
        strcpy(file_system[i].file_content, file_contents[i]);
        file_system[i].file_size = file_sizes[i];
    }
}

void display_files(File* file_system, int num_files) {
    printf("File Name\t\tFile Size\n");
    for (int i = 0; i < num_files; i++) {
        printf("%s\t\t%d\n", file_system[i].file_name, file_system[i].file_size);
    }
}

void search_file(File* file_system, int num_files, char* file_name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            printf("File found: %s\n", file_system[i].file_name);
            printf("File Content: %s\n", file_system[i].file_content);
        }
    }
}

int main() {
    File file_system[MAX_FILES];
    char file_names[MAX_FILES][MAX_FILE_NAME_LENGTH] = {"file1.txt", "file2.txt", "file3.txt"};
    char file_contents[MAX_FILES][MAX_FILE_CONTENT_LENGTH] = {"This is file 1 content.", "This is file 2 content.", "This is file 3 content."};
    int file_sizes[MAX_FILES] = {20, 30, 40};

    create_file(file_system, 3, file_names, file_contents, file_sizes);
    display_files(file_system, 3);
    search_file(file_system, 3, "file2.txt");

    return 0;
}