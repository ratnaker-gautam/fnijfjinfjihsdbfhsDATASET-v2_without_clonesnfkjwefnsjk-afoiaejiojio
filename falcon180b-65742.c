//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1024
#define MAX_NUM_FILES 100

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    char content[MAX_FILE_SIZE];
    int size;
} file_t;

file_t files[MAX_NUM_FILES];
int num_files = 0;

void create_file(char* name, char* content) {
    strcpy(files[num_files].name, name);
    strcpy(files[num_files].content, content);
    files[num_files].size = strlen(content);
    num_files++;
}

void delete_file(char* name) {
    int i;
    for(i=0; i<num_files; i++) {
        if(strcmp(files[i].name, name) == 0) {
            memset(files[i].content, 0, sizeof(files[i].content));
            strcpy(files[i].name, "");
            files[i].size = 0;
            num_files--;
            return;
        }
    }
}

void rename_file(char* old_name, char* new_name) {
    int i;
    for(i=0; i<num_files; i++) {
        if(strcmp(files[i].name, old_name) == 0) {
            strcpy(files[i].name, new_name);
            return;
        }
    }
}

void display_files() {
    int i;
    for(i=0; i<num_files; i++) {
        printf("%s (%d bytes)\n", files[i].name, files[i].size);
    }
}

int main() {
    create_file("test1.txt", "Hello World!");
    create_file("test2.txt", "This is a test.");
    display_files();

    rename_file("test1.txt", "hello.txt");
    display_files();

    delete_file("test2.txt");
    display_files();

    return 0;
}