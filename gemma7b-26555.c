//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
  char title[50];
  char author[50];
  int quantity;
  int genre;
};

struct BookLibrary {
  struct Book books[MAX_BOOKS];
  int numBooks;
};

void initializeBookLibrary(struct BookLibrary *library) {
  library->numBooks = 0;
}

void addBookToLibrary(struct BookLibrary *library, struct Book book) {
  library->books[library->numBooks] = book;
  library->numBooks++;
}

void printBookList(struct BookLibrary *library) {
  for (int i = 0; i < library->numBooks; i++) {
    printf("%s by %s (Quantity: %d, Genre: %d)\n", library->books[i].title, library->books[i].author, library->books[i].quantity, library->books[i].genre);
  }
}

int main() {
  struct BookLibrary library;
  initializeBookLibrary(&library);

  struct Book book1 = {"The Lord of the Flies", "William Golding", 5, 1};
  addBookToLibrary(&library, book1);

  struct Book book2 = {"To Kill a Mockingbird", "Harper Lee", 3, 2};
  addBookToLibrary(&library, book2);

  struct Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 2, 3};
  addBookToLibrary(&library, book3);

  printBookList(&library);

  return 0;
}