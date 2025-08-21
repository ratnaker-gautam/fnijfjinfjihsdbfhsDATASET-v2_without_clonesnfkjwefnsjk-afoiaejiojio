//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: automated
// Ebook Reader Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store book information
typedef struct {
  char title[100];
  char author[100];
  char genre[100];
  int page_count;
} Book;

// Structure to store user information
typedef struct {
  char username[100];
  char password[100];
  int access_level;
} User;

// Function to display book information
void display_book(Book *book) {
  printf("Title: %s\n", book->title);
  printf("Author: %s\n", book->author);
  printf("Genre: %s\n", book->genre);
  printf("Page Count: %d\n", book->page_count);
}

// Function to display user information
void display_user(User *user) {
  printf("Username: %s\n", user->username);
  printf("Password: %s\n", user->password);
  printf("Access Level: %d\n", user->access_level);
}

int main() {
  // Initialize book information
  Book book1 = {"The Great Gatsby", "F. Scott Fitzgerald", "Classic Novel", 200};
  Book book2 = {"To Kill a Mockingbird", "Harper Lee", "Classic Novel", 200};
  Book book3 = {"1984", "George Orwell", "Dystopian Novel", 300};

  // Initialize user information
  User user1 = {"john.doe", "password123", 1};
  User user2 = {"jane.doe", "password456", 2};

  // Display book information
  display_book(&book1);
  display_book(&book2);
  display_book(&book3);

  // Display user information
  display_user(&user1);
  display_user(&user2);

  return 0;
}