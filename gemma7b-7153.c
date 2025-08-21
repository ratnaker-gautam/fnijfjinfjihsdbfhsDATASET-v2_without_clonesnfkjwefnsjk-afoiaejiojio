//Gemma-7B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  system("clear");
  printf("Welcome to the mystifying C Phone Book!\n");

  struct Node {
    char name[20];
    int number;
    struct Node* next;
  } *head = NULL;

  struct Node* newNode(char* name, int number) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    strcpy(newNode->name, name);
    newNode->number = number;
    newNode->next = NULL;
    return newNode;
  }

  void insert(struct Node* newNode) {
    if (head == NULL) {
      head = newNode;
    } else {
      struct Node* current = head;
      while (current->next) {
        current = current->next;
      }
      current->next = newNode;
    }
  }

  void search(char* name) {
    struct Node* current = head;
    while (current) {
      if (strcmp(current->name, name) == 0) {
        printf("Name: %s\n", current->name);
        printf("Number: %d\n", current->number);
        return;
      }
      current = current->next;
    }
    printf("Name not found.\n");
  }

  printf("Please enter the name of the person you want to search for: ");
  char name[20];
  scanf("%s", name);

  search(name);

  return 0;
}