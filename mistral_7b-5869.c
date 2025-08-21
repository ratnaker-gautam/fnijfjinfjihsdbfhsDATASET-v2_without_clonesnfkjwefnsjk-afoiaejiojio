//MISTRAL-7B DATASET v1.0 Category: File system simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_COUNT 10

typedef struct File {
    char name[MAX_FILE_NAME_LENGTH];
    int is_directory;
    char content[1024];
} File;

File directory[MAX_FILE_COUNT];
int current_index = 0;

void create_file(const char *filename) {
    if (current_index >= MAX_FILE_COUNT) {
        printf("Error: Maximum file count reached\n");
        return;
    }

    strcpy(directory[current_index].name, filename);
    directory[current_index].is_directory = 0;
    current_index++;
}

void delete_file(const char *filename) {
    int i;
    for (i = 0; i < current_index; i++) {
        if (strcmp(directory[i].name, filename) == 0) {
            memmove(&directory[i], &directory[i + 1], (current_index - i - 1) * sizeof(File));
            current_index--;
            return;
        }
    }

    printf("Error: File not found\n");
}

void write_file(const char *filename, const char *content, int length) {
    int i;
    for (i = 0; i < current_index; i++) {
        if (strcmp(directory[i].name, filename) == 0) {
            strcpy(directory[i].content, content);
            return;
        }
    }

    printf("Error: File not found\n");
}

void read_file(const char *filename) {
    int i;
    for (i = 0; i < current_index; i++) {
        if (strcmp(directory[i].name, filename) == 0) {
            printf("%s\n", directory[i].content);
            return;
        }
    }

    printf("Error: File not found\n");
}

void list_files() {
    int i;
    for (i = 0; i < current_index; i++) {
        printf("%s\n", directory[i].name);
    }
}

int main() {
    create_file("file1.txt");
    create_file("file2.txt");

    write_file("file1.txt", "Hello World!", 13);
    write_file("file2.txt", "This is a test.", 14);

    list_files();

    read_file("file1.txt");
    read_file("file3.txt"); // should display error message

    delete_file("file1.txt");
    list_files();

    return 0;
}