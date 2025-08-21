//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 50
#define MAX_FILE_SIZE 1024
#define ROOT_DIR_INDEX 1

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    unsigned char data[MAX_FILE_SIZE];
    int size;
} File;

int num_files;
File *root_dir;

void create_file(char *name) {
    if (num_files >= MAX_FILE_NAME_LENGTH) {
        printf("Error: File system is full.\n");
        return;
    }

    File *file = &root_dir[num_files];
    strcpy(file->name, name);
    file->size = 0;

    num_files++;
}

void delete_file(char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(root_dir[i].name, name) == 0) {
            memset(root_dir[i].data, 0, MAX_FILE_SIZE);
            root_dir[i].size = 0;
            break;
        }
    }
}

void write_to_file(char *name, unsigned char *data, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(root_dir[i].name, name) == 0) {
            memcpy(root_dir[i].data + root_dir[i].size, data, size);
            root_dir[i].size += size;
            break;
        }
    }
}

void read_from_file(char *name, unsigned char *data, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(root_dir[i].name, name) == 0) {
            memcpy(data, root_dir[i].data, size);
            break;
        }
    }
}

int main() {
    root_dir = (File *)malloc(MAX_FILE_NAME_LENGTH * sizeof(File));
    if (root_dir == NULL) {
        printf("Error: Memory allocation failed.\n");
        return 1;
    }

    num_files = 0;
    create_file("test.txt");

    unsigned char data[] = "Hello, world!";
    write_to_file("test.txt", data, strlen((char *)data));

    unsigned char buffer[MAX_FILE_SIZE];
    read_from_file("test.txt", buffer, MAX_FILE_SIZE);
    printf("%s\n", buffer);

    delete_file("test.txt");

    return 0;
}