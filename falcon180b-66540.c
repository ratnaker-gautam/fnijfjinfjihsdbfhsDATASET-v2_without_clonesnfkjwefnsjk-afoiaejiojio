//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 100
#define MAX_PAGES 10000

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    int pages;
    int id;
} Book;

Book books[MAX_BOOKS];
int numBooks = 0;

void addBook(char* title, char* author, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Too many books!\n");
        return;
    }

    strncpy(books[numBooks].title, title, MAX_TITLE_LEN);
    strncpy(books[numBooks].author, author, MAX_AUTHOR_LEN);
    books[numBooks].pages = pages;
    books[numBooks].id = numBooks;

    numBooks++;
}

void displayBooks() {
    if (numBooks == 0) {
        printf("No books found.\n");
        return;
    }

    for (int i = 0; i < numBooks; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, books[i].title, books[i].author, books[i].pages);
    }
}

void readBook(int bookId) {
    for (int i = 0; i < numBooks; i++) {
        if (books[i].id == bookId) {
            // Read the book here...
            printf("Reading book %s by %s (%d pages)\n", books[i].title, books[i].author, books[i].pages);
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    addBook("The Great Gatsby", "F. Scott Fitzgerald", 180);
    addBook("To Kill a Mockingbird", "Harper Lee", 281);
    addBook("1984", "George Orwell", 328);

    displayBooks();

    int choice = rand() % numBooks;
    readBook(choice);

    return 0;
}