//Falcon2-11B DATASET v1.0 Category: File system simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX_PATH_LENGTH 256
#define MAX_FILES 100

struct file {
    char name[MAX_PATH_LENGTH];
    char content[MAX_PATH_LENGTH];
};

struct file files[MAX_FILES];
int file_count = 0;

void create_file(char* name) {
    if (file_count < MAX_FILES) {
        strncpy(files[file_count].name, name, MAX_PATH_LENGTH);
        files[file_count].content[0] = '\0';
        file_count++;
    }
    else {
        printf("File system is full\n");
    }
}

void read_file(char* name) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s\n", files[i].content);
            break;
        }
    }
}

void write_file(char* name, char* content) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            strncpy(files[i].content, content, MAX_PATH_LENGTH);
            break;
        }
    }
}

void delete_file(char* name) {
    for (int i = 0; i < file_count; i++) {
        if (strcmp(files[i].name, name) == 0) {
            for (int j = i; j < file_count - 1; j++) {
                strcpy(files[j].name, files[j + 1].name);
                strcpy(files[j].content, files[j + 1].content);
            }
            file_count--;
            break;
        }
    }
}

void list_files() {
    for (int i = 0; i < file_count; i++) {
        printf("%s\n", files[i].name);
    }
}

int main() {
    create_file("file1.txt");
    create_file("file2.txt");

    read_file("file1.txt");
    read_file("file2.txt");

    write_file("file1.txt", "Hello, World!");
    write_file("file2.txt", "This is a test");

    list_files();

    delete_file("file1.txt");
    delete_file("file2.txt");

    list_files();

    return 0;
}