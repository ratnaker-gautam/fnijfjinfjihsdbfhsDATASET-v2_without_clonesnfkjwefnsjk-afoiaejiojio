//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 100

typedef struct {
  char *lines[MAX_LINES];
  int num_lines;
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

  book->num_lines = 0;
  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    book->lines[book->num_lines] = strdup(line);
    book->num_lines++;
  }

  fclose(file);

  return book;
}

void free_book(Book *book) {
  for (int i = 0; i < book->num_lines; i++) {
    free(book->lines[i]);
  }
  free(book);
}

void print_book(Book *book) {
  for (int i = 0; i < book->num_lines; i++) {
    printf("%s", book->lines[i]);
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    printf("Usage: %s <filename>\n", argv[0]);
    return EXIT_FAILURE;
  }

  Book *book = load_book(argv[1]);
  if (book == NULL) {
    printf("Error loading book: %s\n", argv[1]);
    return EXIT_FAILURE;
  }

  print_book(book);

  free_book(book);

  return EXIT_SUCCESS;
}