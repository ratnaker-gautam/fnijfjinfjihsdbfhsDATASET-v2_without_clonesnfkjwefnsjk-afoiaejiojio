//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *title;
  char *author;
  int num_pages;
  char *text;
} Book;

Book *read_book(char *filename) {
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    return NULL;
  }

  Book *book = malloc(sizeof(Book));
  if (book == NULL) {
    fclose(fp);
    return NULL;
  }

  char line[1024];
  while (fgets(line, sizeof(line), fp) != NULL) {
    if (strncmp(line, "Title: ", 7) == 0) {
      book->title = strdup(line + 7);
    } else if (strncmp(line, "Author: ", 8) == 0) {
      book->author = strdup(line + 8);
    } else if (strncmp(line, "Num_pages: ", 11) == 0) {
      book->num_pages = atoi(line + 11);
    } else if (strncmp(line, "Text: ", 6) == 0) {
      book->text = strdup(line + 6);
    }
  }

  fclose(fp);

  return book;
}

void free_book(Book *book) {
  if (book == NULL) {
    return;
  }

  free(book->title);
  free(book->author);
  free(book->text);
  free(book);
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  Book *book = read_book(argv[1]);
  if (book == NULL) {
    fprintf(stderr, "Error: could not read book\n");
    return 1;
  }

  printf("Title: %s\n", book->title);
  printf("Author: %s\n", book->author);
  printf("Num_pages: %d\n", book->num_pages);
  printf("Text:\n%s\n", book->text);

  free_book(book);

  return 0;
}