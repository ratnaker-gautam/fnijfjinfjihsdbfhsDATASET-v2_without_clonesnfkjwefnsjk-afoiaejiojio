//Gemma-7B DATASET v1.0 Category: File system simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DIR 10
#define MAX_FILE 20

typedef struct Node {
    char name[20];
    struct Node* next;
    struct Node* dir;
} Node;

Node* newNode(char* name) {
    Node* newNode = malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = NULL;
    newNode->dir = NULL;
    return newNode;
}

void insertDir(Node* node, char* dirName) {
    Node* newDir = newNode(dirName);
    if (node->dir == NULL) {
        node->dir = newDir;
    } else {
        node->dir->next = newDir;
    }
}

void insertFile(Node* node, char* fileName) {
    Node* newFile = newNode(fileName);
    if (node->dir == NULL) {
        printf("Error: Directory does not exist.\n");
    } else {
        insertDir(node->dir, fileName);
    }
}

void listDir(Node* node) {
    printf("Directory: ");
    for (Node* dir = node->dir; dir; dir = dir->next) {
        printf("%s ", dir->name);
    }
    printf("\n");
}

void listFiles(Node* node) {
    for (Node* dir = node->dir; dir; dir = dir->next) {
        printf("Directory: %s\n", dir->name);
        for (Node* file = dir->dir; file; file = file->next) {
            printf("File: %s\n", file->name);
        }
    }
}

int main() {
    Node* root = newNode("Root");
    insertDir(root, "Home");
    insertDir(root, "Work");
    insertDir(root, "Games");
    insertFile(root, "Home/Documents/file.txt");
    insertFile(root, "Work/Project/main.c");
    insertFile(root, "Games/Xbox/games.txt");

    listFiles(root);
    listDir(root);

    return 0;
}