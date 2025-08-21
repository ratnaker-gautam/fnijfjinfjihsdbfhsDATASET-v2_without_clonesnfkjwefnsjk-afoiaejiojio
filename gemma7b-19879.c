//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct Node {
  char name[MAX];
  struct Node* next;
  struct Node* prev;
} Node;

struct Node** createList() {
  struct Node** head = (struct Node**)malloc(sizeof(struct Node*) * MAX);
  *head = NULL;
  return head;
}

void insertAtTail(struct Node** head, char* name) {
  struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
  strcpy(newNode->name, name);
  newNode->next = NULL;
  newNode->prev = *head;

  if (*head == NULL) {
    *head = newNode;
  } else {
    (*head)->prev->next = newNode;
  }
}

void printList(struct Node** head) {
  struct Node* current = *head;
  while (current) {
    printf("%s ", current->name);
    current = current->next;
  }
  printf("\n");
}

int main() {
  struct Node** head = createList();
  insertAtTail(head, "A");
  insertAtTail(head, "B");
  insertAtTail(head, "C");
  insertAtTail(head, "D");
  insertAtTail(head, "E");

  printList(head);

  // Find the route from A to D

  struct Node* current = *head;
  while (strcmp(current->name, "A") != 0) {
    current = current->next;
  }

  struct Node* destination = current;
  while (strcmp(destination->name, "D") != 0) {
    destination = destination->next;
  }

  printf("The route from A to D is: ");
  printf("%s ", current->name);
  printf("-> ");
  printf("%s\n", destination->name);

  return 0;
}