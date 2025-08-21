//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_WORDS 1000

typedef struct {
    char title[100];
    char author[100];
    char words[MAX_WORDS][100];
    int numWords;
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, char* word) {
    int i;
    for (i = 0; i < numBooks; i++) {
        if (strcmp(books[i].title, title) == 0) {
            strcat(books[i].words[books[i].numWords], word);
            books[i].numWords++;
            return;
        }
    }
    strcpy(books[numBooks].title, title);
    strcpy(books[numBooks].author, author);
    strcpy(books[numBooks].words[0], word);
    books[numBooks].numWords = 1;
    numBooks++;
}

void printBook(Book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Words: %d\n", book.numWords);
    int i;
    for (i = 0; i < book.numWords; i++) {
        printf("%s ", book.words[i]);
    }
    printf("\n");
}

void searchBook(Book* books, int numBooks, char* title) {
    int i;
    for (i = 0; i < numBooks; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printBook(books[i]);
            return;
        }
    }
    printf("Book not found.\n");
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Great Gatsby", "F. Scott Fitzgerald", "In my younger and more vulnerable years my father gave me some advice that I've been turning over in my mind ever since.");
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", "When he was nearly thirteen, my brother Jem got his arm badly broken at the elbow.");
    addBook(books, numBooks, "Pride and Prejudice", "Jane Austen", "It is a truth universally acknowledged, that a single man in possession of a good fortune, must be in want of a wife.");

    char searchTitle[100];
    printf("Enter the title of the book you want to search: ");
    scanf("%s", searchTitle);
    searchBook(books, numBooks, searchTitle);

    return 0;
}