//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_AUTHOR_LEN 50
#define MAX_TITLE_LEN 20

typedef struct Book {
  char title[MAX_TITLE_LEN];
  char author[MAX_AUTHOR_LEN];
  int quantity;
} Book;

Book books[MAX_BOOKS];

void initBooks() {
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

  printf("Error: No space for new book.\n");
}

void updateBookQuantity(char *title, int quantity) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      books[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Book not found.\n");
}

void searchBooks(char *title, char *author) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0 && strcmp(books[i].author, author) == 0) {
      printf("Book: %s, Author: %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
    }
  }

  printf("No book found.\n");
}

int main() {
  initBooks();

  addBook("The Lord of the Flies", "William Golding", 5);
  addBook("The Great Gatsby", "F. Scott Fitzgerald", 10);
  addBook("To Kill a Mockingbird", "Harper Lee", 7);

  updateBookQuantity("The Lord of the Flies", 12);

  searchBooks("The Lord of the Flies", "William Golding");

  return 0;
}