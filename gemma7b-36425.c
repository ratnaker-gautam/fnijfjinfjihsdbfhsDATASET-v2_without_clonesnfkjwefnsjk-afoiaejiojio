//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_AUTHORS 50

typedef struct Book {
  char title[50];
  char author[50];
  int quantity;
} Book;

typedef struct Author {
  char name[50];
  int books_written;
} Author;

Book books[MAX_BOOKS];
Author authors[MAX_AUTHORS];

void addBook(Book book) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (books[i].title[0] == '\0') {
      books[i] = book;
      return;
    }
  }

  printf("Error: Library is full.\n");
}

void addAuthor(Author author) {
  for (int i = 0; i < MAX_AUTHORS; i++) {
    if (authors[i].name[0] == '\0') {
      authors[i] = author;
      return;
    }
  }

  printf("Error: Author list is full.\n");
}

void searchBook(char *title) {
  for (int i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(books[i].title, title) == 0) {
      printf("Book: %s\n", books[i].title);
      printf("Author: %s\n", books[i].author);
      printf("Quantity: %d\n", books[i].quantity);
      return;
    }
  }

  printf("Book not found.\n");
}

void searchAuthor(char *name) {
  for (int i = 0; i < MAX_AUTHORS; i++) {
    if (strcmp(authors[i].name, name) == 0) {
      printf("Author: %s\n", authors[i].name);
      printf("Books written: %d\n", authors[i].books_written);
      return;
    }
  }

  printf("Author not found.\n");
}

int main() {
  Book book1 = {"The Lord of the Flies", "William Golding", 50};
  addBook(book1);

  Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 20};
  addBook(book2);

  Author author1 = {"William Golding", 2};
  addAuthor(author1);

  Author author2 = {"F. Scott Fitzgerald", 1};
  addAuthor(author2);

  searchBook("The Lord of the Flies");
  searchAuthor("William Golding");

  return 0;
}