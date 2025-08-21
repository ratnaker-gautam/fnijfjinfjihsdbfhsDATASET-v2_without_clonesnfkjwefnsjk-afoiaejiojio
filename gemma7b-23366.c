//Gemma-7B DATASET v1.0 Category: Sorting ; Style: creative
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

typedef struct Node {
  int data;
  struct Node* next;
} Node;

void insertAtTail(Node* head, int data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (head == NULL) {
    head = newNode;
  } else {
    head->next = newNode;
  }
}

void sortList(Node* head) {
  Node* current = head;
  Node* previous = NULL;

  while (current) {
    Node* next = current->next;

    if (previous && current->data < previous->data) {
      swap(current, previous);
    }

    previous = current;
    current = next;
  }

  head = previous;
}

void swap(Node* a, Node* b) {
  int temp = a->data;
  a->data = b->data;
  b->data = temp;
}

int main() {
  Node* head = NULL;

  insertAtTail(head, 4);
  insertAtTail(head, 2);
  insertAtTail(head, 8);
  insertAtTail(head, 3);
  insertAtTail(head, 6);

  sortList(head);

  printf("Sorted list:");
  while (head) {
    printf(" %d", head->data);
    head = head->next;
  }

  printf("\n");

  return 0;
}