//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_NAME 100
#define MAX_AUTHOR 100
#define MAX_PAGES 1000

typedef struct {
    char name[MAX_NAME];
    char author[MAX_AUTHOR];
    int pages;
} Book;

void addBook(Book* books, int count, char* name, char* author, int pages) {
    if (count >= MAX_BOOKS) {
        printf("Error: Maximum number of books reached.\n");
        return;
    }

    strcpy(books[count].name, name);
    strcpy(books[count].author, author);
    books[count].pages = pages;

    count++;
}

void displayBooks(Book* books, int count) {
    printf("Name\tAuthor\tPages\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\t%d\n", books[i].name, books[i].author, books[i].pages);
    }
}

void searchBookByName(Book* books, int count, char* name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(books[i].name, name) == 0) {
            printf("Book found: %s by %s (%d pages)\n", books[i].name, books[i].author, books[i].pages);
            return;
        }
    }

    printf("Book not found.\n");
}

void searchBookByAuthor(Book* books, int count, char* author) {
    for (int i = 0; i < count; i++) {
        if (strcmp(books[i].author, author) == 0) {
            printf("Book found: %s by %s (%d pages)\n", books[i].name, books[i].author, books[i].pages);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    Book books[MAX_BOOKS];
    int count = 0;

    addBook(books, count, "The Great Gatsby", "F. Scott Fitzgerald", 180);
    addBook(books, count, "To Kill a Mockingbird", "Harper Lee", 281);
    addBook(books, count, "1984", "George Orwell", 328);

    displayBooks(books, count);

    searchBookByName(books, count, "The Great Gatsby");
    searchBookByAuthor(books, count, "Harper Lee");

    return 0;
}