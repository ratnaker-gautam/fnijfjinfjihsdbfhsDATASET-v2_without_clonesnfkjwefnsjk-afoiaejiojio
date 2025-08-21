//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct book {
  char title[50];
  char author[50];
  int pages;
  float price;
};

void print_book(struct book *b) {
  printf("Title: %s\n", b->title);
  printf("Author: %s\n", b->author);
  printf("Pages: %d\n", b->pages);
  printf("Price: %.2f\n\n", b->price);
}

int main() {
  struct book books[3] = {
    {"The Catcher in the Rye", "J.D. Salinger", 277, 8.99},
    {"The Great Gatsby", "F. Scott Fitzgerald", 180, 10.99},
    {"1984", "George Orwell", 328, 9.99}
  };

  int choice;
  do {
    printf("Menu:\n");
    printf("1. List books\n");
    printf("2. Print book details\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        for (int i = 0; i < 3; i++) {
          printf("%d. %s\n", i + 1, books[i].title);
        }
        break;
      case 2:
        int book_index;
        printf("Enter the book number: ");
        scanf("%d", &book_index);
        if (book_index >= 1 && book_index <= 3) {
          print_book(&books[book_index - 1]);
        } else {
          printf("Invalid book number.\n");
        }
        break;
      case 3:
        printf("Exiting...\n");
        break;
      default:
        printf("Invalid choice.\n");
        break;
    }
  } while (choice != 3);

  return 0;
}