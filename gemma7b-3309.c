//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Book {
  char title[50];
  char author[50];
  char genre[50];
  int quantity;
  struct Book* next;
} Book;

Book* insertBook(Book* head) {
  Book* newBook = (Book*)malloc(sizeof(Book));
  printf("Enter book title: ");
  scanf("%s", newBook->title);
  printf("Enter author's name: ");
  scanf("%s", newBook->author);
  printf("Enter genre: ");
  scanf("%s", newBook->genre);
  printf("Enter quantity: ");
  scanf("%d", &newBook->quantity);
  newBook->next = head;
  return newBook;
}

void searchBook(Book* head, char* title) {
  Book* currentBook = head;
  while (currentBook) {
    if (strcmp(currentBook->title, title) == 0) {
      printf("Book found:\n");
      printf("Title: %s\n", currentBook->title);
      printf("Author: %s\n", currentBook->author);
      printf("Genre: %s\n", currentBook->genre);
      printf("Quantity: %d\n", currentBook->quantity);
      break;
    }
    currentBook = currentBook->next;
  }
  if (currentBook == NULL) {
    printf("Book not found.\n");
  }
}

int main() {
  Book* head = NULL;
  char searchTitle[50];

  printf("Welcome to the Music Library Management System!\n");
  printf("Please select an option:\n");
  printf("1. Insert a book\n");
  printf("2. Search for a book\n");
  printf("Enter your choice: ");

  int choice = scanf("%d");

  switch (choice) {
    case 1:
      insertBook(head);
      break;
    case 2:
      printf("Enter book title: ");
      scanf("%s", searchTitle);
      searchBook(head, searchTitle);
      break;
    default:
      printf("Invalid choice.\n");
  }

  return 0;
}