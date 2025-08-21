//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50

typedef struct file {
    char name[MAX_FILE_NAME];
    int size;
    char data[100];
} File;

File files[MAX_FILES];
int num_files = 0;

void create_file(char* name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: No more space for files.\n");
        return;
    }

    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("Error: File already exists.\n");
            return;
        }
    }

    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void read_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("File contents:\n");
            for (int j = 0; j < files[i].size; j++) {
                printf("%c", files[i].data[j]);
            }
            printf("\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void write_file(char* name, char* data, int size) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (size > files[i].size) {
                printf("Error: File too large.\n");
                return;
            }

            for (int j = 0; j < size; j++) {
                files[i].data[j] = data[j];
            }

            printf("File written successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

void delete_file(char* name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].name, 0, MAX_FILE_NAME);
            memset(files[i].data, 0, 100);
            num_files--;

            printf("File deleted successfully.\n");
            return;
        }
    }

    printf("Error: File not found.\n");
}

int main() {
    create_file("test.txt", 50);
    write_file("test.txt", "Hello, world! ", 13);
    read_file("test.txt");
    delete_file("test.txt");

    return 0;
}