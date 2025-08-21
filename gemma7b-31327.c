//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
  char title[50];
  char author[50];
  int quantity;
  float price;
};

struct Book library[MAX_BOOKS];

void addBook(char* title, char* author, int quantity, float price) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (library[i].quantity == 0) {
      strcpy(library[i].title, title);
      strcpy(library[i].author, author);
      library[i].quantity = quantity;
      library[i].price = price;
      return;
    }
  }

  printf("Error: Library is full!");
}

void searchBook(char* title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(library[i].title, title) == 0) {
      printf("Title: %s\n", library[i].title);
      printf("Author: %s\n", library[i].author);
      printf("Quantity: %d\n", library[i].quantity);
      printf("Price: %.2f\n", library[i].price);
      return;
    }
  }

  printf("Book not found!");
}

void updateBookQuantity(char* title, int quantity) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(library[i].title, title) == 0) {
      library[i].quantity = quantity;
      return;
    }
  }

  printf("Book not found!");
}

void removeBook(char* title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(library[i].title, title) == 0) {
      library[i].quantity = 0;
      return;
    }
  }

  printf("Book not found!");
}

int main() {
  addBook("Neuromancer", "William Gibson", 5, 15.0);
  addBook("The Time Machine", "H.G. Wells", 3, 20.0);
  addBook("Do Androids Dream of Electric Sheep?", "Philip K. Dick", 2, 12.0);

  searchBook("Neuromancer");
  updateBookQuantity("The Time Machine", 7);
  removeBook("Do Androids Dream of Electric Sheep?");

  searchBook("The Time Machine");

  return 0;
}