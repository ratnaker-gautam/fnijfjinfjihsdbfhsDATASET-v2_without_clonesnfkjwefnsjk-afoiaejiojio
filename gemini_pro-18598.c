//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_BOOK_LENGTH 1000000

// Structure to store a book.
typedef struct book {
  char *title;
  char *author;
  char *text;
  int length;
} book;

// Function to read a book from a file.
book *read_book(char *filename) {
  // Allocate memory for the book.
  book *b = malloc(sizeof(book));
  if (b == NULL) {
    fprintf(stderr, "Error: could not allocate memory for book.\n");
    return NULL;
  }

  // Open the file.
  FILE *fp = fopen(filename, "r");
  if (fp == NULL) {
    fprintf(stderr, "Error: could not open file %s.\n", filename);
    free(b);
    return NULL;
  }

  // Read the title.
  char line[MAX_LINE_LENGTH];
  if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
    fprintf(stderr, "Error: could not read title from file %s.\n", filename);
    fclose(fp);
    free(b);
    return NULL;
  }
  b->title = strdup(line);

  // Read the author.
  if (fgets(line, MAX_LINE_LENGTH, fp) == NULL) {
    fprintf(stderr, "Error: could not read author from file %s.\n", filename);
    fclose(fp);
    free(b->title);
    free(b);
    return NULL;
  }
  b->author = strdup(line);

  // Read the text.
  b->text = malloc(MAX_BOOK_LENGTH);
  if (b->text == NULL) {
    fprintf(stderr, "Error: could not allocate memory for text.\n");
    fclose(fp);
    free(b->title);
    free(b->author);
    free(b);
    return NULL;
  }
  int i = 0;
  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
    strcpy(b->text + i, line);
    i += strlen(line);
  }
  b->length = i;

  // Close the file.
  fclose(fp);

  // Return the book.
  return b;
}

// Function to free the memory allocated for a book.
void free_book(book *b) {
  free(b->title);
  free(b->author);
  free(b->text);
  free(b);
}

// Function to print a book.
void print_book(book *b) {
  printf("Title: %s\n", b->title);
  printf("Author: %s\n", b->author);
  printf("Text:\n%s\n", b->text);
}

// Main function.
int main(int argc, char *argv[]) {
  // Check if the user specified a filename.
  if (argc < 2) {
    fprintf(stderr, "Error: no filename specified.\n");
    return 1;
  }

  // Read the book from the file.
  book *b = read_book(argv[1]);
  if (b == NULL) {
    return 1;
  }

  // Print the book.
  print_book(b);

  // Free the memory allocated for the book.
  free_book(b);

  return 0;
}