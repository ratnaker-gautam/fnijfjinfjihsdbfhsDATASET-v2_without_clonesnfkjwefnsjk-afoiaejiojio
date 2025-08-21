//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
  char title[20];
  char author[20];
  int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(char* title, char* author, int quantity) {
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

void searchBook(char* title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      printf("Book: %s by %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
      return;
    }
  }

  printf("Book not found!");
}

void updateBookQuantity(char* title, int quantity) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      books[i].quantity = quantity;
      return;
    }
  }

  printf("Book not found!");
}

void printBooks() {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity > 0) {
      printf("Book: %s by %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
    }
  }
}

int main() {
  addBook("The Lord of the Rings", "J.R.R. Tolkien", 10);
  addBook("The Hobbit", "J.R.R. Tolkien", 5);
  addBook("The Wizard of Oz", "L. Frank Baum", 7);

  searchBook("The Lord of the Rings");
  updateBookQuantity("The Hobbit", 12);
  printBooks();

  return 0;
}