//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_TITLE 50
#define MAX_AUTHOR 20
#define MAX_PAGES 100

// Define a struct to store book information
struct book {
  char title[MAX_BOOK_TITLE];
  char author[MAX_AUTHOR];
  int pages;
};

// Function to print a happy message
void print_happy_message() {
  printf("😊 Hey there, ebook reader! 📚👋\n");
}

// Function to print a message when a book is opened
void print_book_opened() {
  printf("📚📖 Opening book... 😄\n");
}

// Function to print a message when a page is turned
void print_page_turned(int page_num) {
  printf("📚📖 Page %d turned! 😃\n", page_num);
}

// Function to print a message when the book is closed
void print_book_closed() {
  printf("📚📖 Closing book... 😌\n");
}

int main() {
  // Define a book object
  struct book book = {
    "A Happy Little Book",
    "Bob Smith",
    100
  };

  // Print a happy message
  print_happy_message();

  // Open the book
  print_book_opened();

  // Print a message for each page turned
  for (int i = 1; i <= book.pages; i++) {
    print_page_turned(i);
  }

  // Close the book
  print_book_closed();

  return 0;
}