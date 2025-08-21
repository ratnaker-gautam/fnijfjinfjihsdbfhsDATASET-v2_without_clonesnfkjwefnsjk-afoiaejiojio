//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct Node {
  int data;
  struct Node* next;
} Node;

int main() {
  Node* head = NULL;
  Insert(head, 10);
  Insert(head, 20);
  Insert(head, 30);
  Insert(head, 40);
  Insert(head, 50);

  Search(head, 30);

  return 0;
}

void Insert(Node** head, int data) {
  Node* newNode = (Node*)malloc(sizeof(Node));
  newNode->data = data;
  newNode->next = NULL;

  if (*head == NULL) {
    *head = newNode;
  } else {
    (*head)->next = newNode;
    *head = newNode;
  }
}

void Search(Node* head, int data) {
  while (head) {
    if (head->data == data) {
      printf("Data found: %d\n", data);
      return;
    } else if (head->data < data) {
      head = head->next;
    } else {
      return;
    }
  }

  printf("Data not found: %d\n", data);
}