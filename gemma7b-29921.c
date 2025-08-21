//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: cheerful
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
  book->price = 0.0f;
  strcpy(book->title, "");
  strcpy(book->author, "");
}

void displayBooks() {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity > 0) {
      printf("%s by %s, %d copies, $%.2f\n", books[i].title, books[i].author, books[i].quantity, books[i].price);
    }
  }
}

void updateBookQuantity(struct book *book, int quantity) {
  book->quantity = quantity;
}

void updateBookPrice(struct book *book, float price) {
  book->price = price;
}

void updateBookTitle(struct book *book, char *title) {
  strcpy(book->title, title);
}

void updateBookAuthor(struct book *book, char *author) {
  strcpy(book->author, author);
}

int main() {
  addBook(&books[0]);
  addBook(&books[1]);
  addBook(&books[2]);

  displayBooks();

  updateBookQuantity(&books[0], 10);
  updateBookPrice(&books[1], 12.50f);
  updateBookTitle(&books[2], "New Book Title");

  displayBooks();

  return 0;
}