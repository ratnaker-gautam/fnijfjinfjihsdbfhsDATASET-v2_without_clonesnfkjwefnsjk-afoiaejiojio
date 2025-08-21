//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: invasive
// C Database Simulation Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_BOOKS 1000
#define MAX_BORROW_DAYS 30

// Structures for users and books
typedef struct {
  char name[30];
  int age;
  char email[50];
} User;

typedef struct {
  char title[50];
  char author[30];
  int copies;
  int available;
} Book;

// Functions for user and book management
void addUser(User users[], int *usersCount, char *name, int age, char *email) {
  if (*usersCount < MAX_USERS) {
    strcpy(users[*usersCount].name, name);
    users[*usersCount].age = age;
    strcpy(users[*usersCount].email, email);
    (*usersCount)++;
  }
}

void addBook(Book books[], int *booksCount, char *title, char *author, int copies) {
  if (*booksCount < MAX_BOOKS) {
    strcpy(books[*booksCount].title, title);
    strcpy(books[*booksCount].author, author);
    books[*booksCount].copies = copies;
    books[*booksCount].available = copies;
    (*booksCount)++;
  }
}

void borrowBook(Book books[], int *booksCount, char *title, char *email, int borrowDays) {
  int i;
  for (i = 0; i < *booksCount; i++) {
    if (strcmp(books[i].title, title) == 0 && books[i].available > 0) {
      books[i].available--;
      printf("Book %s borrowed by %s for %d days.\n", title, email, borrowDays);
      break;
    }
  }
}

void returnBook(Book books[], int *booksCount, char *title, char *email) {
  int i;
  for (i = 0; i < *booksCount; i++) {
    if (strcmp(books[i].title, title) == 0 && books[i].available < books[i].copies) {
      books[i].available++;
      printf("Book %s returned by %s.\n", title, email);
      break;
    }
  }
}

int main() {
  // Initialize variables
  User users[MAX_USERS];
  int usersCount = 0;
  Book books[MAX_BOOKS];
  int booksCount = 0;
  char userName[30], userEmail[50], bookTitle[50], bookAuthor[30];
  int userAge, borrowDays;

  // Add users
  addUser(users, &usersCount, "Alice", 25, "alice@example.com");
  addUser(users, &usersCount, "Bob", 30, "bob@example.com");
  addUser(users, &usersCount, "Charlie", 35, "charlie@example.com");

  // Add books
  addBook(books, &booksCount, "Book 1", "Author 1", 10);
  addBook(books, &booksCount, "Book 2", "Author 2", 20);
  addBook(books, &booksCount, "Book 3", "Author 3", 30);

  // Borrow books
  borrowBook(books, &booksCount, "Book 1", "alice@example.com", 10);
  borrowBook(books, &booksCount, "Book 2", "bob@example.com", 20);
  borrowBook(books, &booksCount, "Book 3", "charlie@example.com", 30);

  // Return books
  returnBook(books, &booksCount, "Book 1", "alice@example.com");
  returnBook(books, &booksCount, "Book 2", "bob@example.com");
  returnBook(books, &booksCount, "Book 3", "charlie@example.com");

  return 0;
}