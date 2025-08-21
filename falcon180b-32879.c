//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILES 100
#define MAX_FILE_SIZE 1024

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    int size;
    char data[MAX_FILE_SIZE];
} File;

int num_files = 0;
File files[MAX_FILES];

void create_file(char *name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: maximum number of files reached\n");
        return;
    }
    for (int i = 0; i < strlen(name); i++) {
        if (!isalpha(name[i])) {
            printf("Error: invalid file name\n");
            return;
        }
    }
    strcpy(files[num_files].name, name);
    files[num_files].size = size;
    num_files++;
}

void delete_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            memset(files[i].data, 0, files[i].size);
            strcpy(files[i].name, "");
            files[i].size = 0;
            num_files--;
            break;
        }
    }
}

void write_to_file(char *name, char *data) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            int length = strlen(data);
            if (length > files[i].size - strlen(files[i].data)) {
                printf("Error: data too large for file\n");
                return;
            }
            strcat(files[i].data, data);
            break;
        }
    }
}

void read_from_file(char *name) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            printf("%s", files[i].data);
            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    write_to_file("test.txt", "Hello, world!");
    read_from_file("test.txt");
    delete_file("test.txt");
    return 0;
}