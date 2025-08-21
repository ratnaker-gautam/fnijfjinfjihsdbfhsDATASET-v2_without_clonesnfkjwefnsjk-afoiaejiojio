//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_BOOKS 50
#define MAX_TITLE_LENGTH 50
#define MAX_AUTHOR_LENGTH 30

typedef struct {
    int userId;
    char name[MAX_AUTHOR_LENGTH];
} User;

typedef struct {
    int bookId;
    char title[MAX_TITLE_LENGTH];
    int userId;
    int isBorrowed;
} Book;

User users[MAX_USERS];
Book books[MAX_BOOKS];

int userCount = 0;
int bookCount = 0;

void registerUser(int *userId, char *name) {
    if (userCount >= MAX_USERS) {
        printf("Error: Max number of users reached.\n");
        return;
    }

    users[userCount].userId = *userId;
    strcpy(users[userCount].name, name);

    userCount++;
}

void borrowBook(int bookId, int userId) {
    if (bookCount >= MAX_BOOKS) {
        printf("Error: Max number of books reached.\n");
        return;
    }

    if (books[bookId].isBorrowed) {
        printf("Error: Book is already borrowed.\n");
        return;
    }

    strcpy(books[bookId].title, "Book Title"); // Replace this with actual title
    books[bookId].userId = userId;
    books[bookId].isBorrowed = 1;

    bookCount++;
}

void returnBook(int bookId) {
    if (bookId < 0 || bookId >= bookCount) {
        printf("Error: Invalid book ID.\n");
        return;
    }

    books[bookId].isBorrowed = 0;
}

void searchBookByUserId(int userId) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].userId == userId) {
            printf("Book Title: %s\n", books[i].title);
            return;
        }
    }

    printf("Error: Book not found.\n");
}

int main() {
    int userId, bookId;
    char name[MAX_AUTHOR_LENGTH];

    printf("Library Management System\n");

    // Register users
    registerUser(&users[0].userId, "John Doe");
    registerUser(&users[1].userId, "Jane Doe");

    // Borrow books
    borrowBook(0, users[0].userId);
    borrowBook(1, users[1].userId);

    // Return a book
    returnBook(0);

    // Search for a book by user ID
    searchBookByUserId(users[0].userId);

    return 0;
}