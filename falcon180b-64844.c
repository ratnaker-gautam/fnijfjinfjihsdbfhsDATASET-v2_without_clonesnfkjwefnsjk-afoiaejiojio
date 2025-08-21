//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 50
#define MAX_GENRE_LEN 50

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char genre[MAX_GENRE_LEN];
    int pages;
    int year;
} Book;

Book books[MAX_BOOKS];
int num_books = 0;

void add_book(char* title, char* author, char* genre, int pages, int year) {
    if (num_books >= MAX_BOOKS) {
        printf("Error: Too many books.\n");
        return;
    }

    strncpy(books[num_books].title, title, MAX_TITLE_LEN);
    strncpy(books[num_books].author, author, MAX_AUTHOR_LEN);
    strncpy(books[num_books].genre, genre, MAX_GENRE_LEN);
    books[num_books].pages = pages;
    books[num_books].year = year;

    num_books++;
}

void print_books() {
    printf("Book List:\n");
    for (int i = 0; i < num_books; i++) {
        printf("%d. %s by %s (%d pages, %d)\n", i+1, books[i].title, books[i].author, books[i].pages, books[i].year);
    }
}

int main() {
    add_book("The Adventures of Sherlock Holmes", "Sir Arthur Conan Doyle", "Mystery", 296, 1892);
    add_book("The Hound of the Baskervilles", "Sir Arthur Conan Doyle", "Mystery", 256, 1902);
    add_book("A Study in Scarlet", "Sir Arthur Conan Doyle", "Mystery", 128, 1887);
    add_book("The Sign of Four", "Sir Arthur Conan Doyle", "Mystery", 128, 1890);

    print_books();

    return 0;
}