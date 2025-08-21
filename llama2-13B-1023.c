//LLAMA2-13B DATASET v1.0 Category: File system simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <utime.h>

#define BUFFER_SIZE 4096
#define MAX_NAME_LEN 256
#define MAX_FILE_LEN 1024

typedef struct file {
    char *name;
    char *data;
    size_t size;
    struct file *next;
} file_t;

typedef struct directory {
    char *name;
    file_t *head;
    file_t *tail;
} directory_t;

void init_fs(directory_t *root) {
    root->head = NULL;
    root->tail = NULL;
}

void insert_file(directory_t *root, char *name, char *data, size_t size) {
    file_t *new_file = (file_t *) malloc(sizeof(file_t));
    new_file->name = name;
    new_file->data = data;
    new_file->size = size;
    if (root->head == NULL) {
        root->head = new_file;
    } else {
        root->tail->next = new_file;
    }
    root->tail = new_file;
}

void print_file_list(directory_t *root) {
    file_t *current = root->head;
    while (current != NULL) {
        printf("%s\n", current->name);
        current = current->next;
    }
}

void delete_file(directory_t *root, char *name) {
    file_t *current = root->head;
    file_t *prev = NULL;
    while (current != NULL) {
        if (strcmp(current->name, name) == 0) {
            if (prev == NULL) {
                root->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current->name);
            free(current->data);
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void create_file(directory_t *root, char *name, char *data, size_t size) {
    file_t *new_file = (file_t *) malloc(sizeof(file_t));
    new_file->name = name;
    new_file->data = data;
    new_file->size = size;
    insert_file(root, name, data, size);
}

int main() {
    directory_t *root = (directory_t *) malloc(sizeof(directory_t));
    init_fs(root);

    create_file(root, "file1.txt", "hello world", 10);
    create_file(root, "file2.txt", "this is a test", 20);
    create_file(root, "file3.txt", "hello again", 15);

    print_file_list(root);

    delete_file(root, "file2.txt");

    print_file_list(root);

    return 0;
}