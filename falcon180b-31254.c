//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILE_NAME 50

struct file {
    char name[MAX_FILE_NAME];
    int size;
};

void create_file(struct file *files[], int num_files, char *name, int size) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (files[i] == NULL) {
            strcpy(files[i]->name, name);
            files[i]->size = size;
            return;
        }
    }
    printf("Error: File system is full.\n");
}

void delete_file(struct file *files[], int num_files, char *name) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (strcmp(files[i]->name, name) == 0) {
            files[i] = NULL;
            return;
        }
    }
    printf("Error: File not found.\n");
}

void display_files(struct file *files[], int num_files) {
    int i;
    for (i = 0; i < num_files; i++) {
        if (files[i]!= NULL) {
            printf("%s (%d bytes)\n", files[i]->name, files[i]->size);
        }
    }
}

int main() {
    struct file files[MAX_FILES];
    int num_files = 0;

    create_file(files, num_files, "test.txt", 10);
    create_file(files, num_files, "example.doc", 20);
    display_files(files, num_files);

    delete_file(files, num_files, "test.txt");
    display_files(files, num_files);

    return 0;
}