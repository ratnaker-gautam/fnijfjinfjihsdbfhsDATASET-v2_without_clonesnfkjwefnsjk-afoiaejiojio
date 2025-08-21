//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct Book {
  char title[50];
  char author[50];
  int quantity;
} Book;

Book books[MAX_BOOKS];

void initializeBooks() {
  for (int i = 0; i < MAX_BOOKS; i++) {
    books[i].quantity = 0;
  }
}

void addBook(char *title, char *author, int quantity) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity == 0) {
      strcpy(books[i].title, title);
      strcpy(books[i].author, author);
      books[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Library is full!");
}

int searchBook(char *title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      return i;
    }
  }

  return -1;
}

void updateBookQuantity(int index, int quantity) {
  books[index].quantity = quantity;
}

void printBooks() {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity > 0) {
      printf("%s by %s (Q: %d)\n", books[i].title, books[i].author, books[i].quantity);
    }
  }
}

int main() {
  initializeBooks();

  addBook("The Lord of the Flies", "William Golding", 5);
  addBook("The Great Gatsby", "F. Scott Fitzgerald", 2);
  addBook("The Canterbury Tales", "Geoffrey Chaucer", 3);

  printBooks();

  int bookIndex = searchBook("The Lord of the Flies");
  if (bookIndex != -1) {
    updateBookQuantity(bookIndex, 10);
  }

  printBooks();

  return 0;
}