//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
  char title[50];
  char author[50];
  int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(char* title, char* author, int quantity) {
  for(int i = 0; i < MAX_BOOKS; i++) {
    if(books[i].quantity == 0) {
      strcpy(books[i].title, title);
      strcpy(books[i].author, author);
      books[i].quantity = quantity;
      return;
    }
  }

  printf("Error: Library is full!\n");
}

void searchBook(char* title) {
  for(int i = 0; i < MAX_BOOKS; i++) {
    if(strcmp(books[i].title, title) == 0) {
      printf("Title: %s\n", books[i].title);
      printf("Author: %s\n", books[i].author);
      printf("Quantity: %d\n", books[i].quantity);
      return;
    }
  }

  printf("Book not found.\n");
}

int main() {
  addBook("The Lord of the Flies", "William Golding", 10);
  addBook("The Great Gatsby", "F. Scott Fitzgerald", 8);
  addBook("The Catcher in the Rye", "J.D. Salinger", 12);
  addBook("The Hobbit", "J.R.R. Tolkien", 6);

  searchBook("The Lord of the Flies");
  searchBook("The Great Gatsby");
  searchBook("The Catcher in the Rye");
  searchBook("The Hobbit");

  return 0;
}