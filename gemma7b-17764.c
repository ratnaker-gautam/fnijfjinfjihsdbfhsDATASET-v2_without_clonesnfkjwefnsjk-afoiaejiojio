//Gemma-7B DATASET v1.0 Category: Sorting ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 10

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
    (*head)->next = newNode;
  }
}

void sortList(Node** head) {
  // Divide the list into two halves
  Node* mid = partition(head);

  // Sort the two halves recursively
  sortList(&mid);
  sortList(head);

  // Merge the two halves
  merge(head, mid);
}

void partition(Node** head) {
  Node* slow = *head;
  Node* fast = *head;

  while (fast && fast->next) {
    slow = fast->next;
    fast = fast->next->next;
  }

  Node* middle = slow;
  *head = middle->next;
  middle->next = NULL;

  return middle;
}

void merge(Node** head1, Node** head2) {
  Node* tail = NULL;

  while (*head1 && *head2) {
    if ((*head1)->data < (*head2)->data) {
      insertAtTail(tail, (*head1)->data);
      (*head1) = (*head1)->next;
    } else {
      insertAtTail(tail, (*head2)->data);
      (*head2) = (*head2)->next;
    }
    tail = (*head1) ? (*head1) : (*head2);
  }

  insertAtTail(tail, (*head1) ? (*head1)->data : (*head2)->data);

  return;
}

int main() {
  Node* head = NULL;
  insertAtTail(&head, 4);
  insertAtTail(&head, 2);
  insertAtTail(&head, 8);
  insertAtTail(&head, 6);
  insertAtTail(&head, 3);

  sortList(&head);

  while (head) {
    printf("%d ", head->data);
    head = head->next;
  }

  printf("\n");

  return 0;
}