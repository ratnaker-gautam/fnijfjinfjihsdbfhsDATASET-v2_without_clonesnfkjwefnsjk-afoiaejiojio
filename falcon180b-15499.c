//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME_LEN 20

typedef struct {
    char name[MAX_FILE_NAME_LEN];
    int size;
    char *data;
} file_t;

file_t files[MAX_FILES];
int num_files = 0;

void create_file(char *name, int size) {
    if (num_files >= MAX_FILES) {
        printf("Error: too many files\n");
        return;
    }

    strncpy(files[num_files].name, name, MAX_FILE_NAME_LEN);
    files[num_files].size = size;
    files[num_files].data = malloc(size);

    if (files[num_files].data == NULL) {
        printf("Error: out of memory\n");
        return;
    }

    num_files++;
}

void delete_file(char *name) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            free(files[i].data);
            strcpy(files[i].name, "");
            files[i].size = 0;
            break;
        }
    }
}

void read_file(char *name, char *buffer, int size) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size < size) {
                strncpy(buffer, files[i].data, files[i].size);
            } else {
                strncpy(buffer, files[i].data, size);
            }

            break;
        }
    }
}

void write_file(char *name, char *buffer, int size) {
    int i;

    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, name) == 0) {
            if (files[i].size < size) {
                files[i].size = size;
                files[i].data = realloc(files[i].data, size);
            }

            strncpy(files[i].data, buffer, size);

            break;
        }
    }
}

int main() {
    create_file("test.txt", 10);
    write_file("test.txt", "Hello, world!", 13);
    read_file("test.txt", "buffer", 20);
    printf("%s\n", "buffer"); // should print "Hello, world!"
    delete_file("test.txt");

    return 0;
}