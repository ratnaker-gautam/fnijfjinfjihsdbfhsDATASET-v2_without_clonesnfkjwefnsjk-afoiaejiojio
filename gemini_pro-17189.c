//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_BOOK_SIZE 1000000

typedef struct {
  char *text;
  int size;
} Book;

Book *load_book(const char *filename) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    return NULL;
  }

  Book *book = malloc(sizeof(Book));
  if (book == NULL) {
    fclose(file);
    return NULL;
  }

  book->text = malloc(MAX_BOOK_SIZE);
  if (book->text == NULL) {
    fclose(file);
    free(book);
    return NULL;
  }

  book->size = 0;
  while (!feof(file)) {
    char line[MAX_LINE_LENGTH];
    if (fgets(line, MAX_LINE_LENGTH, file) == NULL) {
      break;
    }
    int line_length = strlen(line);
    if (book->size + line_length + 1 >= MAX_BOOK_SIZE) {
      break;
    }
    memcpy(book->text + book->size, line, line_length);
    book->size += line_length;
  }

  fclose(file);

  return book;
}

void free_book(Book *book) {
  free(book->text);
  free(book);
}

void print_book(Book *book) {
  printf("%s", book->text);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  Book *book = load_book(argv[1]);
  if (book == NULL) {
    printf("Error loading book.\n");
    return 1;
  }

  print_book(book);

  free_book(book);

  return 0;
}