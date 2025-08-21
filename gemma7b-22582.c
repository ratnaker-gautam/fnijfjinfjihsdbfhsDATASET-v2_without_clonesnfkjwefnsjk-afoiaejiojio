//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10

typedef struct Book {
    char title[20];
    char author[20];
    int pages;
} Book;

Book books[MAX_BOOKS];

void initializeBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        books[i].title[0] = '\0';
        books[i].author[0] = '\0';
        books[i].pages = 0;
    }
}

void addBook(char *title, char *author, int pages) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].title[0] == '\0') {
            strcpy(books[i].title, title);
            strcpy(books[i].author, author);
            books[i].pages = pages;
            return;
        }
    }

    printf("Error: The library is full!");
}

void listBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].title[0] != '\0') {
            printf("%s by %s ( %d pages )\n", books[i].title, books[i].author, books[i].pages);
        }
    }
}

int main() {
    initializeBooks();

    addBook("The Lord of the Flies", "William Golding", 200);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 180);
    addBook("To Kill a Mockingbird", "Harper Lee", 220);

    listBooks();

    return 0;
}