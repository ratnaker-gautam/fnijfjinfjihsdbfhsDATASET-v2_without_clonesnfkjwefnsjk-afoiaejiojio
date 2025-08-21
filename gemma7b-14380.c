//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOKS 100
#define MAX_AUTHOR 50

typedef struct Book {
  char title[50];
  char author[50];
  int quantity;
} Book;

Book books[MAX_BOOKS];

void initBooks() {
  for (int i = 0; i < MAX_BOOKS; i++) {
    books[i].quantity = 0;
  }
}

void addBook(Book book) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity == 0) {
      strcpy(books[i].title, book.title);
      strcpy(books[i].author, book.author);
      books[i].quantity = book.quantity;
      return;
    }
  }
  printf("Error: Book limit reached.\n");
}

void searchBook(char *title, char *author) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0 && strcmp(books[i].author, author) == 0) {
      printf("Book: %s by %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
    }
  }
  printf("Book not found.\n");
}

int main() {
  initBooks();

  Book book1 = {"The Lord of the Flies", "William Golding", 20};
  addBook(book1);

  Book book2 = {"To Kill a Mockingbird", "Harper Lee", 15};
  addBook(book2);

  searchBook("The Lord of the Flies", "William Golding");
  searchBook("To Kill a Mockingbird", "Harper Lee");

  return 0;
}