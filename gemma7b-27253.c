//Gemma-7B DATASET v1.0 Category: File system simulation ; Style: surprised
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
  Node* newNode = (Node*)malloc(sizeof(Node));
  strcpy(newNode->name, name);
  newNode->next = NULL;
  newNode->dir = NULL;
  return newNode;
}

void addDir(Node* node, char* dirName) {
  Node* newDir = newNode(dirName);
  if (node->dir == NULL) {
    node->dir = newDir;
  } else {
    node->dir->next = newDir;
  }
}

void addFile(Node* node, char* fileName) {
  Node* newFile = newNode(fileName);
  if (node->dir == NULL) {
    printf("Error: No directory selected.\n");
  } else {
    addDir(node->dir, fileName);
  }
}

int main() {
  Node* root = newNode("Root");
  addDir(root, "Directory 1");
  addDir(root, "Directory 2");
  addDir(root, "Directory 3");
  addFile(root->dir->next, "File 1.txt");
  addFile(root->dir->next, "File 2.txt");
  addFile(root->dir, "File 3.txt");

  printf("Files in Directory 1:\n");
  for (Node* file = root->dir->next->dir->next; file; file = file->next) {
    printf("%s\n", file->name);
  }

  return 0;
}