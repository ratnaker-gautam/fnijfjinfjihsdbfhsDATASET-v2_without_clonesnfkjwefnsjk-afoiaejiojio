//Gemma-7B DATASET v1.0 Category: Sorting ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct Node {
  int data;
  struct Node* next;
} Node;

void insertAtTail(Node** head, int data) {
  Node* newNode = malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (*head == NULL) {
    *head = newNode;
  } else {
    ((*head)->next = newNode);
    *head = newNode;
  }
}

void sortList(Node** head) {
  // Divide the list into two halves
  Node* mid = partition(head);

  // Recursively sort each half
  sortList(&mid);
  sortList(head);

  // Merge the two halves
  merge(head, mid);
}

int partition(Node** head) {
  Node* slow = *head;
  Node* fast = *head;

  while (fast && fast->next) {
    slow = fast;
    fast = fast->next->next;
  }

  Node* mid = slow->next;
  slow->next = NULL;

  return mid;
}

void merge(Node** head1, Node** head2) {
  Node* tail = NULL;

  while (*head1 && *head2) {
    if ((*head1)->data < (*head2)->data) {
      insertAtTail(tail, (*head1)->data);
      *head1 = (*head1)->next;
    } else {
      insertAtTail(tail, (*head2)->data);
      *head2 = (*head2)->next;
    }

    tail = *head1;
  }

  if (*head1) {
    insertAtTail(tail, (*head1)->data);
  }

  if (*head2) {
    insertAtTail(tail, (*head2)->data);
  }
}

int main() {
  Node* head = NULL;
  insertAtTail(&head, 4);
  insertAtTail(&head, 2);
  insertAtTail(&head, 8);
  insertAtTail(&head, 3);
  insertAtTail(&head, 6);

  sortList(&head);

  Node* current = head;
  while (current) {
    printf("%d ", current->data);
    current = current->next;
  }

  printf("\n");

  return 0;
}