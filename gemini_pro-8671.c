//GEMINI-pro DATASET v1.0 Category: File Backup System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct file_node {
    char *name;
    char *content;
    size_t size;
    struct file_node *next;
} file_node;

file_node *head = NULL;

void add_file(char *name, char *content, size_t size) {
    file_node *new_file = (file_node *)malloc(sizeof(file_node));
    new_file->name = (char *)malloc(strlen(name) + 1);
    strcpy(new_file->name, name);
    new_file->content = (char *)malloc(size + 1);
    strcpy(new_file->content, content);
    new_file->size = size;
    new_file->next = NULL;

    if (head == NULL) {
        head = new_file;
    } else {
        file_node *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = new_file;
    }
}

void print_files() {
    file_node *temp = head;
    while (temp != NULL) {
        printf("%s: %s\n", temp->name, temp->content);
        temp = temp->next;
    }
}

void save_files(char *filename) {
    FILE *file = fopen(filename, "w");

    file_node *temp = head;
    while (temp != NULL) {
        fprintf(file, "%s:%s\n", temp->name, temp->content);
        temp = temp->next;
    }

    fclose(file);
}

void load_files(char *filename) {
    FILE *file = fopen(filename, "r");

    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        char *name = strtok(line, ":");
        char *content = strtok(NULL, ":");

        add_file(name, content, strlen(content));
    }

    fclose(file);
}

int main() {
    add_file("file1.txt", "This is file 1", 14);
    add_file("file2.txt", "This is file 2", 14);
    add_file("file3.txt", "This is file 3", 14);

    print_files();

    save_files("files.txt");

    head = NULL;

    load_files("files.txt");

    print_files();

    return 0;
}