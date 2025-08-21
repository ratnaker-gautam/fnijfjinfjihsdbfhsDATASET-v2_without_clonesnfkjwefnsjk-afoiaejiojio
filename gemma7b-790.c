//Gemma-7B DATASET v1.0 Category: System administration ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char data[MAX_BUFFER_SIZE];
  struct Node* next;
} Node;

int main() {
  Node* head = NULL;
  char input[MAX_BUFFER_SIZE];
  int choice, i;

  printf("Enter 1 to insert, 2 to delete, 3 to display: ");
  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter data: ");
      scanf("%s", input);
      insertNode(&head, input);
      break;
    case 2:
      printf("Enter data to delete: ");
      scanf("%s", input);
      deleteNode(&head, input);
      break;
    case 3:
      displayNodes(head);
      break;
    default:
      printf("Invalid choice\n");
  }

  return 0;
}

void insertNode(Node** head, char* data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  strcpy(newNode->data, data);
  newNode->next = NULL;

  if (*head == NULL) {
    *head = newNode;
  } else {
    (*head)->next = newNode;
    *head = newNode;
  }
}

void deleteNode(Node** head, char* data) {
  Node* prev = NULL;
  Node* current = *head;

  while (current && strcmp(current->data, data) != 0) {
    prev = current;
    current = current->next;
  }

  if (current) {
    if (prev) {
      prev->next = current->next;
    } else {
      *head = current->next;
    }
    free(current);
  }
}

void displayNodes(Node* head) {
  while (head) {
    printf("%s\n", head->data);
    head = head->next;
  }
}