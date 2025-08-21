//Gemma-7B DATASET v1.0 Category: File Synchronizer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

typedef struct Node {
  struct Node* next;
  char data[BUFFER_SIZE];
} Node;

struct Node* head = NULL;

void addToTail(char* data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->next = NULL;
  strcpy(newNode->data, data);

  if (head == NULL) {
    head = newNode;
  } else {
    head->next = newNode;
    head = newNode;
  }
}

void synchronize(char* file1, char* file2) {
  FILE* filePointer1 = fopen(file1, "r");
  FILE* filePointer2 = fopen(file2, "r");

  char buffer1[BUFFER_SIZE];
  char buffer2[BUFFER_SIZE];

  while (!feof(filePointer1) && !feof(filePointer2)) {
    fread(buffer1, BUFFER_SIZE, 1, filePointer1);
    fread(buffer2, BUFFER_SIZE, 1, filePointer2);

    int i = 0;
    for (i = 0; i < BUFFER_SIZE && buffer1[i] == buffer2[i]; i++) {}

    if (i == BUFFER_SIZE) {
      addToTail(buffer1);
    }
  }

  fclose(filePointer1);
  fclose(filePointer2);
}

int main() {
  synchronize("file1.txt", "file2.txt");

  return 0;
}