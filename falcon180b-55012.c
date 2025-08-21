//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 50
#define MAX_NUM_OF_FILES 100

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int file_size;
    char file_content[MAX_FILE_NAME_LENGTH];
} File;

int num_of_files = 0;
File files[MAX_NUM_OF_FILES];

void create_file(char* name, int size, char* content) {
    if (num_of_files >= MAX_NUM_OF_FILES) {
        printf("Sorry, the file system is full.\n");
        return;
    }

    strcpy(files[num_of_files].file_name, name);
    files[num_of_files].file_size = size;
    strcpy(files[num_of_files].file_content, content);

    num_of_files++;
}

void delete_file(char* name) {
    int i;

    for (i = 0; i < num_of_files; i++) {
        if (strcmp(files[i].file_name, name) == 0) {
            memset(&files[i], 0, sizeof(File));
            num_of_files--;
            printf("File '%s' has been deleted.\n", name);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

void read_file(char* name) {
    int i;

    for (i = 0; i < num_of_files; i++) {
        if (strcmp(files[i].file_name, name) == 0) {
            printf("File content of '%s':\n%s\n", name, files[i].file_content);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

void write_file(char* name, char* content) {
    int i;

    for (i = 0; i < num_of_files; i++) {
        if (strcmp(files[i].file_name, name) == 0) {
            strcpy(files[i].file_content, content);
            printf("File '%s' has been updated.\n", name);
            return;
        }
    }

    printf("File '%s' not found.\n", name);
}

int main() {
    create_file("test.txt", 10, "Hello, World!");
    read_file("test.txt");

    write_file("test.txt", "Sherlock Holmes");
    read_file("test.txt");

    delete_file("test.txt");
    read_file("test.txt");

    return 0;
}