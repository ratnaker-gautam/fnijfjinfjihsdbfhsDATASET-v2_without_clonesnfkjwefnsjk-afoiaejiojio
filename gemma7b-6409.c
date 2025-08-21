//Gemma-7B DATASET v1.0 Category: File system simulation ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_DIR 10
#define MAX_FILE 20

typedef struct Node {
  char name[20];
  struct Node* next;
  struct Node* dir;
} Node;

Node* newNode(char* name) {
  Node* node = (Node*)malloc(sizeof(Node));
  strcpy(node->name, name);
  node->next = NULL;
  node->dir = NULL;
  return node;
}

void addDir(Node* node, char* dirName) {
  Node* newDir = newNode(dirName);
  node->dir = newDir;
}

void addFile(Node* node, char* fileName) {
  Node* newFile = newNode(fileName);
  node->dir->next = newFile;
}

int main() {
  Node* root = newNode("root");
  addDir(root, "home");
  addDir(root, "work");
  addDir(root, "games");

  addFile(root->dir->dir, "documents.txt");
  addFile(root->dir->dir, "pictures.jpg");
  addFile(root->dir->dir, "music.mp3");

  addFile(root->dir->dir->dir, "code.c");

  // Print the file system
  printDir(root);

  return 0;
}

void printDir(Node* node) {
  printf("%s:\n", node->name);
  for (Node* dir = node->dir; dir; dir = dir->next) {
    printf("  %s\n", dir->name);
    for (Node* file = dir->next; file; file = file->next) {
      printf("    %s\n", file->name);
    }
  }
}