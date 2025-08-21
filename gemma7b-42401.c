//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
  char title[50];
  char author[50];
  int quantity;
  float price;
};

struct Book books[MAX_BOOKS];

void addBook(char*, char*, int, float);
void displayBooks();
void searchBook(char*);

int main() {
  addBook("Neuromancer", "William Gibson", 5, 20.0);
  addBook("Blade Runner", "Philip K. Dick", 3, 15.0);
  addBook("The Matrix Reloaded", "The Wachowskis", 2, 12.0);

  displayBooks();

  searchBook("Blade Runner");

  return 0;
}

void addBook(char* title, char* author, int quantity, float price) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity == 0) {
      strcpy(books[i].title, title);
      strcpy(books[i].author, author);
      books[i].quantity = quantity;
      books[i].price = price;
      return;
    }
  }

  printf("Error: Library is full!\n");
}

void displayBooks() {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].quantity > 0) {
      printf("%s by %s (%.2f)\n", books[i].title, books[i].author, books[i].price);
    }
  }
}

void searchBook(char* title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      printf("Found book: %s by %s\n", books[i].title, books[i].author);
      printf("Quantity: %d\n", books[i].quantity);
      printf("Price: %.2f\n", books[i].price);
      return;
    }
  }

  printf("Book not found!\n");
}