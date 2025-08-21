//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 20
#define MAX_FILE_SIZE 100

typedef struct {
    char name[MAX_FILE_NAME];
    char content[MAX_FILE_SIZE];
    int size;
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char* name) {
    if (num_files >= MAX_FILES) {
        printf("Error: Too many files.\n");
        return;
    }

    File* file = &files[num_files];
    strcpy(file->name, name);
    file->size = 0;

    printf("File '%s' created.\n", name);
    num_files++;
}

void open_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' opened.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void close_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' closed.\n", name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_to_file(char* name, char* content) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size >= MAX_FILE_SIZE - strlen(content)) {
                printf("Error: File is full.\n");
                return;
            }

            strcat(files[i].content, content);
            files[i].size += strlen(content);

            printf("'%s' written to file '%s'.\n", content, name);
            return;
        }
    }

    printf("Error: File not found.\n");
}

void read_from_file(char* name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File '%s' contains:\n%s", name, files[i].content);
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("love.txt");
    open_file("love.txt");
    write_to_file("love.txt", "Romeo, Romeo! Wherefore art thou Romeo?");
    write_to_file("love.txt", "Deny thy father and refuse thy name;");
    write_to_file("love.txt", "Or, if thou wilt not, be but sworn my love,");
    write_to_file("love.txt", "And I'll no longer be a Capulet.");
    close_file("love.txt");
    read_from_file("love.txt");

    return 0;
}