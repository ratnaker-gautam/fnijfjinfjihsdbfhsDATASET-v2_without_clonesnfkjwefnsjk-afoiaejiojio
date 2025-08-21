//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: modular
// ebook_reader.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_BOOKS 10
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 50

// Define struct for book
typedef struct {
  char title[MAX_TITLE_LEN];
  char author[MAX_AUTHOR_LEN];
} Book;

// Define struct for library
typedef struct {
  Book books[MAX_BOOKS];
  int num_books;
} Library;

// Define function for adding a book to the library
void add_book(Library *library, const char *title, const char *author) {
  if (library->num_books >= MAX_BOOKS) {
    printf("Error: library is full\n");
    return;
  }

  // Copy book data
  strncpy(library->books[library->num_books].title, title, MAX_TITLE_LEN);
  strncpy(library->books[library->num_books].author, author, MAX_AUTHOR_LEN);

  // Increment book count
  library->num_books++;
}

// Define function for removing a book from the library
void remove_book(Library *library, const char *title) {
  // Find book in library
  int book_index = -1;
  for (int i = 0; i < library->num_books; i++) {
    if (strcmp(library->books[i].title, title) == 0) {
      book_index = i;
      break;
    }
  }

  // If book was found, remove it
  if (book_index != -1) {
    // Move books after the book to be removed
    for (int i = book_index; i < library->num_books - 1; i++) {
      library->books[i] = library->books[i + 1];
    }

    // Decrement book count
    library->num_books--;
  } else {
    printf("Error: book not found\n");
  }
}

// Define function for printing the library
void print_library(Library *library) {
  for (int i = 0; i < library->num_books; i++) {
    printf("Book %d: %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
  }
}

int main() {
  // Create library
  Library library;
  library.num_books = 0;

  // Add books to library
  add_book(&library, "Harry Potter", "J.K. Rowling");
  add_book(&library, "The Lord of the Rings", "J.R.R. Tolkien");
  add_book(&library, "To Kill a Mockingbird", "Harper Lee");
  add_book(&library, "The Alchemist", "Paulo Coelho");

  // Print library
  print_library(&library);

  // Remove a book from the library
  remove_book(&library, "The Lord of the Rings");

  // Print library again
  print_library(&library);

  return 0;
}