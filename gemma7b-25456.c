//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

struct Book {
  char title[50];
  char author[50];
  int quantity;
  int id;
};

void insertBook(struct Book *book) {
  book->id = book->quantity++;
  printf("Book inserted successfully!\n");
}

void searchBook(struct Book *book) {
  int i = 0;
  for (i = 0; i < book->quantity; i++) {
    if (strcmp(book[i].title, book->title) == 0) {
      printf("Book found!\n");
      printf("Title: %s\n", book[i].title);
      printf("Author: %s\n", book[i].author);
      printf("Quantity: %d\n", book[i].quantity);
      break;
    }
  }
  if (i == book->quantity) {
    printf("Book not found!\n");
  }
}

void updateBook(struct Book *book) {
  int i = 0;
  for (i = 0; i < book->quantity; i++) {
    if (strcmp(book[i].title, book->title) == 0) {
      book[i].quantity++;
      printf("Book updated successfully!\n");
      break;
    }
  }
  if (i == book->quantity) {
    printf("Book not found!\n");
  }
}

void deleteBook(struct Book *book) {
  int i = 0;
  for (i = 0; i < book->quantity; i++) {
    if (strcmp(book[i].title, book->title) == 0) {
      book[i].quantity--;
      printf("Book deleted successfully!\n");
      break;
    }
  }
  if (i == book->quantity) {
    printf("Book not found!\n");
  }
}

int main() {
  struct Book book[MAX];
  int i = 0;

  for (i = 0; i < MAX; i++) {
    book[i].id = book[i].quantity = 0;
  }

  insertBook(book);
  insertBook(book);
  insertBook(book);
  insertBook(book);

  searchBook(book);
  updateBook(book);
  deleteBook(book);

  searchBook(book);

  return 0;
}