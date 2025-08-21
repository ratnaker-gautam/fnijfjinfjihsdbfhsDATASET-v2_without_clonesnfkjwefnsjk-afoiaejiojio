//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct book {
  char title[50];
  char author[50];
  int quantity;
  float price;
};

struct book books[MAX_BOOKS];

void addBook(struct book *book) {
  book->quantity = 0;
  strcpy(book->title, "");
  strcpy(book->author, "");
  book->price = 0.0;
}

void updateBook(struct book *book) {
  book->quantity++;
  strcpy(book->title, book->title);
  strcpy(book->author, book->author);
  book->price = book->price;
}

void searchBook(struct book *books, char *title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      printf("Title: %s\n", books[i].title);
      printf("Author: %s\n", books[i].author);
      printf("Quantity: %d\n", books[i].quantity);
      printf("Price: %.2f\n", books[i].price);
      return;
    }
  }
  printf("Book not found.\n");
}

int main() {
  addBook(&books[0]);
  addBook(&books[1]);
  addBook(&books[2]);

  updateBook(&books[0]);
  updateBook(&books[1]);

  searchBook(&books[0], "Book 1");

  return 0;
}