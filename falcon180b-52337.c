//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FILES 1000
#define MAX_FILE_NAME_LEN 50
#define MAX_FILE_CONTENT_LEN 1000

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    char content[MAX_FILE_CONTENT_LEN];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char *name, char *content) {
    if (num_files >= MAX_FILES) {
        printf("Error: Maximum number of files reached.\n");
        return;
    }

    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);

    num_files++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME_LEN);
            memset(files[i].content, 0, MAX_FILE_CONTENT_LEN);

            num_files--;
            return;
        }
    }

    printf("Error: File not found.\n");
}

void list_files() {
    int i;

    printf("File Name\t\tFile Content\n");
    for (i = 0; i < num_files; i++) {
        printf("%s\t\t%s\n", files[i].name, files[i].content);
    }
}

void main() {
    srand(time(NULL));

    char *file_content = "This is a sample file content. ";

    create_file("file1.txt", file_content);
    create_file("file2.txt", file_content);

    list_files();

    delete_file("file1.txt");

    list_files();

    return 0;
}