//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_WINDOW_SIZE 256

typedef struct Node {
  struct Node* next;
  int data;
} Node;

int main() {
  Node* head = NULL;
  int windowSize = MAX_WINDOW_SIZE;
  int count = 0;
  char command;

  printf("Enter command (a/d/c/s/q): ");
  scanf(" %c", &command);

  switch (command) {
    case 'a':
      insertNode(&head, windowSize, count);
      count++;
      break;
    case 'd':
      deleteNode(&head, windowSize, count);
      count--;
      break;
    case 'c':
      compress(head, windowSize);
      break;
    case 's':
      expand(head, windowSize);
      break;
    case 'q':
      quit(head);
      break;
  }

  return 0;
}

void insertNode(Node** head, int windowSize, int count) {
  Node* newNode = malloc(sizeof(Node));
  newNode->next = NULL;
  newNode->data = count;

  if (*head == NULL) {
    *head = newNode;
  } else {
    (*head)->next = newNode;
  }

  if (count >= windowSize) {
    deleteNode(head, windowSize, count);
  }
}

void deleteNode(Node** head, int windowSize, int count) {
  Node* previous = NULL;
  Node* current = *head;

  while (current) {
    if (current->data == count) {
      if (previous) {
        previous->next = current->next;
      } else {
        *head = current->next;
      }
      free(current);
      break;
    }
    previous = current;
    current = current->next;
  }

  if (count - 1 >= windowSize) {
    insertNode(head, windowSize, count - 1);
  }
}

void compress(Node* head, int windowSize) {
  Node* current = head;
  int previousData = -1;
  int count = 0;

  while (current) {
    if (previousData == current->data) {
      count++;
    } else {
      printf("%d ", previousData);
      previousData = current->data;
      count = 1;
    }
  }

  printf("%d ", previousData);
}

void expand(Node* head, int windowSize) {
  Node* current = head;
  int previousData = -1;
  int count = 0;

  while (current) {
    if (previousData == current->data) {
      count++;
    } else {
      printf("%d ", previousData);
      previousData = current->data;
      count = 1;
    }
  }

  printf("%d ", previousData);
}

void quit(Node* head) {
  Node* current = head;
  while (current) {
    free(current);
    current = current->next;
  }
  head = NULL;
}