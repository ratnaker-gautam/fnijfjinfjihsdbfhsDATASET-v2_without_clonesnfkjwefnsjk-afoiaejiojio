//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
  char title[50];
  char author[50];
  char genre[50];
  int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity == 0) {
      books[i] = book;
      return;
    }
  }

  printf("Error: Library is full.\n");
}

void searchBook(char *title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      printf("Title: %s\n", books[i].title);
      printf("Author: %s\n", books[i].author);
      printf("Genre: %s\n", books[i].genre);
      printf("Quantity: %d\n", books[i].quantity);
      return;
    }
  }

  printf("Book not found.\n");
}

int main() {
  Book book1 = {"The Lord of the Flies", "William Golding", "Coming-of-age", 5};
  Book book2 = {"To Kill a Mockingbird", "Harper Lee", "Classic", 10};
  Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", "Jazz", 7};

  addBook(book1);
  addBook(book2);
  addBook(book3);

  searchBook("The Lord of the Flies");

  return 0;
}