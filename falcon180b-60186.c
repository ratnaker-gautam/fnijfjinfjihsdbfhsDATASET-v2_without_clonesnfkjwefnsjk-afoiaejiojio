//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 50
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    int pages;
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Too many books.\n");
        return;
    }
    strncpy(books[numBooks].title, title, MAX_TITLE_LEN);
    strncpy(books[numBooks].author, author, MAX_AUTHOR_LEN);
    books[numBooks].pages = pages;
    numBooks++;
}

void displayBooks(Book* books, int numBooks) {
    printf("Book List:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, books[i].title, books[i].author, books[i].pages);
    }
}

void searchBook(Book* books, int numBooks, char* searchTerm) {
    int found = 0;
    for (int i = 0; i < numBooks; i++) {
        if (strstr(books[i].title, searchTerm) || strstr(books[i].author, searchTerm)) {
            printf("%s\n", books[i].title);
            found = 1;
        }
    }
    if (!found) {
        printf("No results found.\n");
    }
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Catcher in the Rye", "J.D. Salinger", 277);
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", 281);
    addBook(books, numBooks, "Pride and Prejudice", "Jane Austen", 279);

    displayBooks(books, numBooks);

    char searchTerm[MAX_TITLE_LEN];
    printf("Enter a search term: ");
    scanf("%s", searchTerm);
    searchBook(books, numBooks, searchTerm);

    return 0;
}