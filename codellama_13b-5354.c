//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_LINE_LENGTH 1024
#define MAX_BOOK_TITLE_LENGTH 64
#define MAX_AUTHOR_LENGTH 64
#define MAX_GENRE_LENGTH 64
#define MAX_BOOK_COUNT 10

// Define structs
typedef struct {
  char title[MAX_BOOK_TITLE_LENGTH];
  char author[MAX_AUTHOR_LENGTH];
  char genre[MAX_GENRE_LENGTH];
  char text[MAX_LINE_LENGTH];
} Book;

typedef struct {
  Book books[MAX_BOOK_COUNT];
  int book_count;
} Library;

// Define functions
void print_menu() {
  printf("============================================================\n");
  printf(" 1. Add new book\n");
  printf(" 2. Remove book\n");
  printf(" 3. Search for book\n");
  printf(" 4. Exit\n");
  printf("============================================================\n");
  printf("Enter your choice: ");
}

void add_book(Library *library) {
  Book book;
  printf("Enter book title: ");
  scanf("%63s", book.title);
  printf("Enter book author: ");
  scanf("%63s", book.author);
  printf("Enter book genre: ");
  scanf("%63s", book.genre);
  printf("Enter book text: ");
  fgets(book.text, MAX_LINE_LENGTH, stdin);
  library->books[library->book_count++] = book;
}

void remove_book(Library *library) {
  int index;
  printf("Enter book index to remove: ");
  scanf("%d", &index);
  if (index >= 0 && index < library->book_count) {
    library->book_count--;
    for (int i = index; i < library->book_count; i++) {
      library->books[i] = library->books[i + 1];
    }
  } else {
    printf("Invalid index\n");
  }
}

void search_book(Library *library) {
  char title[MAX_BOOK_TITLE_LENGTH];
  printf("Enter book title to search: ");
  scanf("%63s", title);
  for (int i = 0; i < library->book_count; i++) {
    if (strcmp(library->books[i].title, title) == 0) {
      printf("Book found: %s by %s (%s)\n", library->books[i].title, library->books[i].author, library->books[i].genre);
      printf("Text: %s\n", library->books[i].text);
      break;
    }
  }
}

int main() {
  Library library;
  library.book_count = 0;
  int choice;
  do {
    print_menu();
    scanf("%d", &choice);
    switch (choice) {
      case 1:
        add_book(&library);
        break;
      case 2:
        remove_book(&library);
        break;
      case 3:
        search_book(&library);
        break;
      case 4:
        break;
      default:
        printf("Invalid choice\n");
    }
  } while (choice != 4);
  return 0;
}