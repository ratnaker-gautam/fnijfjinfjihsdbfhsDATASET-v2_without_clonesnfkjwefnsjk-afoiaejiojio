//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_CONTENT_LENGTH 500

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char file_content[MAX_FILE_CONTENT_LENGTH];
    int file_size;
} File;

File file_system[MAX_FILES];
int num_files = 0;

void create_file(char* file_name, char* file_content) {
    if (num_files >= MAX_FILES) {
        printf("Error: File system is full.\n");
        return;
    }

    int file_size = strlen(file_content);
    if (file_size > MAX_FILE_CONTENT_LENGTH) {
        printf("Error: File content is too long.\n");
        return;
    }

    strcpy(file_system[num_files].file_name, file_name);
    strcpy(file_system[num_files].file_content, file_content);
    file_system[num_files].file_size = file_size;

    num_files++;
}

void delete_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            memset(file_system[i].file_content, 0, MAX_FILE_CONTENT_LENGTH);
            num_files--;
            printf("File %s deleted.\n", file_name);
            return;
        }
    }

    printf("File %s not found.\n", file_name);
}

void display_file(char* file_name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(file_system[i].file_name, file_name) == 0) {
            printf("File content: %s\n", file_system[i].file_content);
            return;
        }
    }

    printf("File %s not found.\n", file_name);
}

int main() {
    create_file("test.txt", "Hello, world!");
    display_file("test.txt");

    delete_file("test.txt");
    display_file("test.txt");

    return 0;
}