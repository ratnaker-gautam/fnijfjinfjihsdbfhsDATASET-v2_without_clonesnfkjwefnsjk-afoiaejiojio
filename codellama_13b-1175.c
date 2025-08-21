//Code Llama-13B DATASET v1.0 Category: Linked list operations ; Style: energetic
// Linked List Operations Example Program
#include <stdio.h>
#include <stdlib.h>

// Linked list node structure
struct Node {
  int data;
  struct Node* next;
};

// Prototypes
void insertNode(struct Node** head, int data);
void deleteNode(struct Node** head, int data);
void printList(struct Node* head);

int main() {
  // Create a linked list
  struct Node* head = NULL;
  insertNode(&head, 1);
  insertNode(&head, 2);
  insertNode(&head, 3);
  insertNode(&head, 4);

  // Delete a node
  deleteNode(&head, 2);

  // Print the list
  printList(head);

  // Free the list
  freeList(head);

  return 0;
}

// Insert a node at the beginning of the list
void insertNode(struct Node** head, int data) {
  struct Node* newNode = (struct Node*) malloc(sizeof(struct Node));
  newNode->data = data;
  newNode->next = *head;
  *head = newNode;
}

// Delete a node from the list
void deleteNode(struct Node** head, int data) {
  struct Node* temp = *head;
  struct Node* prev = NULL;

  while (temp != NULL && temp->data != data) {
    prev = temp;
    temp = temp->next;
  }

  if (temp == NULL) {
    return;
  }

  if (prev == NULL) {
    *head = temp->next;
  } else {
    prev->next = temp->next;
  }

  free(temp);
}

// Print the list
void printList(struct Node* head) {
  struct Node* temp = head;
  while (temp != NULL) {
    printf("%d ", temp->data);
    temp = temp->next;
  }
  printf("\n");
}

// Free the list
void freeList(struct Node* head) {
  struct Node* temp = head;
  while (temp != NULL) {
    struct Node* next = temp->next;
    free(temp);
    temp = next;
  }
}