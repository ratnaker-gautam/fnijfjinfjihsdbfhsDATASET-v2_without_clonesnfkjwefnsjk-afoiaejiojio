//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LEN 64
#define MAX_FILE_SIZE 1024
#define NUM_FILES 10

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[MAX_FILE_SIZE];
    int size;
} file_t;

file_t files[NUM_FILES];
int num_files = 0;

void print_files() {
    printf("Files:\n");
    for (int i = 0; i < num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int add_file(char* name, char* content) {
    if (num_files >= NUM_FILES) {
        printf("Error: maximum number of files reached.\n");
        return -1;
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    files[num_files].size = strlen(content);

    num_files++;

    return 0;
}

int remove_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LEN);
            memset(files[i].content, 0, MAX_FILE_SIZE);
            files[i].size = 0;

            num_files--;

            return 0;
        }
    }

    printf("Error: file not found.\n");
    return -1;
}

int rename_file(char* old_name, char* new_name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);

            return 0;
        }
    }

    printf("Error: file not found.\n");
    return -1;
}

int main() {
    add_file("file1.txt", "Hello, world!");
    add_file("file2.txt", "This is a test.");

    print_files();

    rename_file("file1.txt", "new_file.txt");

    print_files();

    remove_file("new_file.txt");

    print_files();

    return 0;
}