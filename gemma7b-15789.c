//Gemma-7B DATASET v1.0 Category: Sorting ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Node {
  char data;
  struct Node* next;
} Node;

void swap(Node* a, Node* b) {
  char temp = a->data;
  a->data = b->data;
  b->data = temp;
}

int main() {
  Node* head = NULL;
  for (int i = 0; i < MAX_SIZE; i++) {
    head = insert(head, i + 'a');
  }

  sort(head);

  for (Node* current = head; current; current = current->next) {
    printf("%c ", current->data);
  }

  printf("\n");

  return 0;
}

void insert(Node* head, char data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (head == NULL) {
    head = newNode;
  } else {
    head->next = newNode;
  }

  return head;
}

void sort(Node* head) {
  for (Node* current = head; current; current = current->next) {
    for (Node* comparison = current->next; comparison; comparison = comparison->next) {
      if (current->data > comparison->data) {
        swap(current, comparison);
      }
    }
  }
}