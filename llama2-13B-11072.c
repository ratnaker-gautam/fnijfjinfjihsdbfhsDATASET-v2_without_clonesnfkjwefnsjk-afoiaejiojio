//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: artistic
// The Great Library of Eleria

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOKS 100
#define MAX_AUTHORS 50
#define MAX_PAGES 500

typedef struct book {
  char title[50];
  char author[20];
  int pages;
} Book;

typedef struct author {
  char name[20];
  int born;
  int died;
} Author;

typedef struct library {
  Book books[MAX_BOOKS];
  Author authors[MAX_AUTHORS];
} Library;

void init_library(Library *lib) {
  int i, j;

  for (i = 0; i < MAX_BOOKS; i++) {
    lib->books[i].title[0] = '\0';
    lib->books[i].author[0] = '\0';
    lib->books[i].pages = 0;
  }

  for (j = 0; j < MAX_AUTHORS; j++) {
    lib->authors[j].name[0] = '\0';
    lib->authors[j].born = 0;
    lib->authors[j].died = 0;
  }
}

void add_book(Library *lib, char *title, char *author, int pages) {
  int i;

  for (i = 0; i < MAX_BOOKS; i++) {
    if (strcmp(lib->books[i].title, title) == 0) {
      lib->books[i].pages += pages;
      return;
    }
  }

  printf("Error: Book not found in library\n");
}

void add_author(Library *lib, char *name, int born, int died) {
  int i;

  for (i = 0; i < MAX_AUTHORS; i++) {
    if (strcmp(lib->authors[i].name, name) == 0) {
      lib->authors[i].born = born;
      lib->authors[i].died = died;
      return;
    }
  }

  printf("Error: Author not found in library\n");
}

void print_library(Library *lib) {
  int i, j;

  printf("The Great Library of Eleria\n");

  for (i = 0; i < MAX_BOOKS; i++) {
    printf("Book: %s, Author: %s, Pages: %d\n",
           lib->books[i].title, lib->books[i].author, lib->books[i].pages);
  }

  for (j = 0; j < MAX_AUTHORS; j++) {
    printf("Author: %s, Born: %d, Died: %d\n",
           lib->authors[j].name, lib->authors[j].born, lib->authors[j].died);
  }
}

int main() {
  Library lib;

  srand(time(NULL));

  init_library(&lib);

  for (int i = 0; i < 10; i++) {
    char title[50];
    char author[20];
    int pages;

    printf("Add book to library: ");
    fgets(title, 50, stdin);
    fgets(author, 20, stdin);
    pages = rand() % 500 + 1;

    add_book(&lib, title, author, pages);
  }

  for (int j = 0; j < 5; j++) {
    char name[20];
    int born, died;

    printf("Add author to library: ");
    fgets(name, 20, stdin);
    born = rand() % 100 + 1;
    died = rand() % 100 + 1;

    add_author(&lib, name, born, died);
  }

  print_library(&lib);

  return 0;
}