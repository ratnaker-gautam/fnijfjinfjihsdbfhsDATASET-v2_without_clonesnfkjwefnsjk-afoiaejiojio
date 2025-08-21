//Gemma-7B DATASET v1.0 Category: Performance-Critical Component ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_MEMORY 1024
#define MAX_STRING_LENGTH 256

typedef struct Node {
  int data;
  struct Node* next;
} Node;

typedef struct MemoryManager {
  Node** memory;
  int size;
  int used;
} MemoryManager;

MemoryManager* createMemoryManager() {
  MemoryManager* manager = malloc(sizeof(MemoryManager));
  manager->memory = NULL;
  manager->size = MAX_MEMORY;
  manager->used = 0;
  return manager;
}

void insertNode(MemoryManager* manager, int data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (manager->used == manager->size) {
    expandMemory(manager);
  }

  manager->used++;

  if (manager->memory == NULL) {
    manager->memory = &newNode;
  } else {
    Node* tail = manager->memory;
    while (tail->next) {
      tail = tail->next;
    }
    tail->next = newNode;
  }
}

void expandMemory(MemoryManager* manager) {
  int newSize = manager->size * 2;
  Node** newMemory = malloc(newSize * sizeof(Node));

  for (int i = 0; i < manager->used; i++) {
    insertNode(manager, manager->memory[i]->data);
  }

  free(manager->memory);
  manager->memory = newMemory;
  manager->size = newSize;
}

int main() {
  MemoryManager* manager = createMemoryManager();

  for (int i = 0; i < 100; i++) {
    insertNode(manager, rand() % 100);
  }

  return 0;
}