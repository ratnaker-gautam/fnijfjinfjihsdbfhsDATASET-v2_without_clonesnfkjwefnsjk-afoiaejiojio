//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_FILE_CONTENT_LEN 1024
#define MAX_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[MAX_FILE_CONTENT_LEN];
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached\n");
        return;
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);

    num_files++;
}

void delete_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, strlen(files[i].content));
            num_files--;
            return;
        }
    }

    printf("Error: File not found\n");
}

void write_to_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strcpy(files[i].content, content);
            return;
        }
    }

    printf("Error: File not found\n");
}

void read_from_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].content);
            return;
        }
    }

    printf("Error: File not found\n");
}

int main() {
    create_file("test1.txt", "Hello World!");
    create_file("test2.txt", "This is a test");
    write_to_file("test1.txt", "Hello Universe!");
    read_from_file("test1.txt");
    read_from_file("test2.txt");
    delete_file("test1.txt");
    read_from_file("test1.txt"); // Should print an empty string
    return 0;
}