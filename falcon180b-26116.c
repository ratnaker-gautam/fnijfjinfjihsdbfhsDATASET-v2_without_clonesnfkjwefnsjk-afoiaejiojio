//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Cyberpunk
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
    int index;
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Cannot add more books.\n");
        return;
    }

    strcpy(books[numBooks].title, title);
    strcpy(books[numBooks].author, author);
    books[numBooks].pages = pages;
    books[numBooks].index = numBooks;

    numBooks++;
}

void displayBooks(Book* books, int numBooks) {
    printf("Book List:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("%d. %s by %s (%d pages)\n", i+1, books[i].title, books[i].author, books[i].pages);
    }
}

void searchBook(Book* books, int numBooks, char* searchTerm) {
    int matches = 0;
    printf("Search Results:\n");
    for (int i = 0; i < numBooks; i++) {
        if (strstr(books[i].title, searchTerm) || strstr(books[i].author, searchTerm)) {
            printf("%d. %s by %s (%d pages)\n", i+1, books[i].title, books[i].author, books[i].pages);
            matches++;
        }
    }

    if (matches == 0) {
        printf("No results found.\n");
    }
}

int main() {
    int numBooks = 0;
    Book books[MAX_BOOKS];

    addBook(books, numBooks, "Neuromancer", "William Gibson", 271);
    addBook(books, numBooks, "Snow Crash", "Neal Stephenson", 440);
    addBook(books, numBooks, "The Diamond Age", "Neal Stephenson", 455);
    addBook(books, numBooks, "Altered Carbon", "Richard K. Morgan", 378);
    addBook(books, numBooks, "Do Androids Dream of Electric Sheep?", "Philip K. Dick", 190);

    displayBooks(books, numBooks);

    char searchTerm[MAX_TITLE_LEN];
    printf("Enter a search term: ");
    scanf("%s", searchTerm);

    searchBook(books, numBooks, searchTerm);

    return 0;
}