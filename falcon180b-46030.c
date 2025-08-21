//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LENGTH 20
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH+1];
    int size;
    char content[MAX_FILE_SIZE+1];
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char *name, int size, char *content) {
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    strcpy(files[num_files].content, content);
    num_files++;
}

void display_files() {
    printf("File Name\tSize\n");
    for (int i=0; i<num_files; i++) {
        printf("%s\t%d\n", files[i].name, files[i].size);
    }
}

void read_file(char *name) {
    int i;
    for (i=0; i<num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File Content:\n%s\n", files[i].content);
            return;
        }
    }
    printf("File Not Found\n");
}

int main() {
    create_file("file1.txt", 10, "Hello World!");
    create_file("file2.txt", 20, "This is a test file.");
    display_files();
    read_file("file1.txt");
    read_file("file2.txt");
    read_file("file3.txt");
    return 0;
}