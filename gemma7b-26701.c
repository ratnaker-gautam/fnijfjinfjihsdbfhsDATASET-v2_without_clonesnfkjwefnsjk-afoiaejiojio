//Gemma-7B DATASET v1.0 Category: Compression algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Node {
  char data;
  struct Node* next;
} Node;

Node* compress(char* data, int size) {
  Node* head = NULL;
  int i = 0;
  char prev = '\0';
  char current = '\0';
  int count = 0;

  for (i = 0; i < size; i++) {
    current = data[i];
    if (prev == current) {
      count++;
    } else {
      if (head == NULL) {
        head = malloc(sizeof(Node));
        head->data = prev;
        head->next = NULL;
      } else {
        Node* newNode = malloc(sizeof(Node));
        newNode->data = prev;
        newNode->next = head;
        head = newNode;
      }
      prev = current;
      count = 1;
    }
  }

  return head;
}

int main() {
  char* data = "AABBBAACCFFFF";
  int size = strlen(data);

  Node* head = compress(data, size);

  printf("Compressed data:");
  for (Node* current = head; current; current = current->next) {
    printf("%c (%d) ", current->data, current->next ? current->next->data - current->data : -1);
  }

  printf("\n");

  return 0;
}