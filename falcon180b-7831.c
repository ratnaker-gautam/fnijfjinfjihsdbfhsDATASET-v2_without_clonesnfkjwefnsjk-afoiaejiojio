//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
  int data;
  int position;
} Element;

Element arr[MAX_SIZE];

void initialize() {
  int i;
  for(i=0; i<MAX_SIZE; i++) {
    arr[i].data = -1;
    arr[i].position = -1;
  }
}

void insert(int data) {
  int i;
  for(i=0; i<MAX_SIZE; i++) {
    if(arr[i].data == -1) {
      arr[i].data = data;
      arr[i].position = i;
      return;
    }
  }
  printf("Error: Array is full\n");
}

void delete(int data) {
  int i;
  for(i=0; i<MAX_SIZE; i++) {
    if(arr[i].data == data) {
      arr[i].data = -1;
      arr[i].position = -1;
      return;
    }
  }
  printf("Error: Element not found\n");
}

void search(int data) {
  int i;
  for(i=0; i<MAX_SIZE; i++) {
    if(arr[i].data == data) {
      printf("Element found at position %d\n", arr[i].position);
      return;
    }
  }
  printf("Element not found\n");
}

int main() {
  int choice, data;
  initialize();
  while(1) {
    printf("\n");
    printf("1. Insert\n");
    printf("2. Delete\n");
    printf("3. Search\n");
    printf("4. Exit\n");
    printf("\n");
    scanf("%d", &choice);
    switch(choice) {
      case 1:
        printf("Enter data to insert: ");
        scanf("%d", &data);
        insert(data);
        break;
      case 2:
        printf("Enter data to delete: ");
        scanf("%d", &data);
        delete(data);
        break;
      case 3:
        printf("Enter data to search: ");
        scanf("%d", &data);
        search(data);
        break;
      case 4:
        exit(0);
      default:
        printf("Invalid choice\n");
    }
  }
  return 0;
}