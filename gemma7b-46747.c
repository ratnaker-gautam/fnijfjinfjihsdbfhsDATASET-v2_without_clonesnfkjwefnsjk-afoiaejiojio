//Gemma-7B DATASET v1.0 Category: Memory management ; Style: configurable
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
  struct Node* next;
  void* data;
} Node;

Node* head = NULL;

void insert(void* data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (head == NULL) {
    head = newNode;
  } else {
    head->next = newNode;
    head = newNode;
  }
}

void freeMem(void* data) {
  Node* current = head;
  Node* previous = NULL;

  while (current) {
    if (current->data == data) {
      if (previous) {
        previous->next = current->next;
      } else {
        head = current->next;
      }
      free(current);
      current = previous;
    } else {
      previous = current;
      current = current->next;
    }
  }

  if (head == NULL) {
    head = NULL;
  }
}

int main() {
  insert(10);
  insert(20);
  insert(30);
  insert(40);
  insert(50);

  freeMem(20);

  printMem();

  return 0;
}

void printMem() {
  Node* current = head;

  while (current) {
    printf("%d ", (int)current->data);
    current = current->next;
  }

  printf("\n");
}