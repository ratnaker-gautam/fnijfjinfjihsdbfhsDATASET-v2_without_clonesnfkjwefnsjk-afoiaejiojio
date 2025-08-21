//Falcon-180B DATASET v1.0 Category: File system simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FILENAME_LEN 100
#define MAX_FILE_SIZE 1024 * 1024 // 1 MB

// Node structure for the file system
typedef struct node {
    char filename[MAX_FILENAME_LEN];
    char content[MAX_FILE_SIZE];
    int size;
    struct node* next;
} Node;

// File system structure
Node* root = NULL;

void create_file(char* filename, char* content) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        printf("Error: Out of memory\n");
        return;
    }
    strcpy(new_node->filename, filename);
    strcpy(new_node->content, content);
    new_node->size = strlen(content);
    new_node->next = NULL;

    if (root == NULL) {
        root = new_node;
    } else {
        Node* temp = root;
        while (temp->next!= NULL) {
            temp = temp->next;
        }
        temp->next = new_node;
    }
}

void delete_file(char* filename) {
    Node* temp = root;
    while (temp!= NULL) {
        if (strcmp(temp->filename, filename) == 0) {
            if (temp == root) {
                root = temp->next;
            } else {
                Node* prev = root;
                while (prev->next!= temp) {
                    prev = prev->next;
                }
                prev->next = temp->next;
            }
            free(temp);
            return;
        }
        temp = temp->next;
    }
    printf("Error: File not found\n");
}

void rename_file(char* old_filename, char* new_filename) {
    Node* temp = root;
    while (temp!= NULL) {
        if (strcmp(temp->filename, old_filename) == 0) {
            strcpy(temp->filename, new_filename);
            return;
        }
        temp = temp->next;
    }
    printf("Error: File not found\n");
}

void read_file(char* filename) {
    Node* temp = root;
    while (temp!= NULL) {
        if (strcmp(temp->filename, filename) == 0) {
            printf("Contents of %s:\n%s", filename, temp->content);
            return;
        }
        temp = temp->next;
    }
    printf("Error: File not found\n");
}

int main() {
    create_file("test.txt", "Hello, world!");
    create_file("test2.txt", "How are you?");
    read_file("test.txt");
    rename_file("test.txt", "hello.txt");
    delete_file("test2.txt");
    return 0;
}