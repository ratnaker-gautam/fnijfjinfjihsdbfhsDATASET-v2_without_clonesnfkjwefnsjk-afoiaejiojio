//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LEN 256
#define MAX_AUTHOR_LEN 64
#define MAX_BOOKS 100

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    int pages;
} Book;

void print_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Pages: %d\n", book->pages);
}

void print_book_list(Book *books, int num_books) {
    for (int i = 0; i < num_books; i++) {
        print_book(&books[i]);
        printf("\n");
    }
}

void add_book(Book *books, int *num_books, char *title, char *author, int pages) {
    if (*num_books >= MAX_BOOKS) {
        printf("Bookshelf is full, cannot add more books.\n");
        return;
    }
    strcpy(books[*num_books].title, title);
    strcpy(books[*num_books].author, author);
    books[*num_books].pages = pages;
    (*num_books)++;
}

void remove_book(Book *books, int *num_books, int index) {
    if (index < 0 || index >= *num_books) {
        printf("Invalid index, cannot remove book.\n");
        return;
    }
    for (int i = index; i < *num_books - 1; i++) {
        books[i] = books[i + 1];
    }
    (*num_books)--;
}

void search_book(Book *books, int num_books, char *title) {
    for (int i = 0; i < num_books; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book found at index %d.\n", i);
            return;
        }
    }
    printf("Book not found.\n");
}

int main() {
    Book books[MAX_BOOKS];
    int num_books = 0;

    add_book(books, &num_books, "The C Programming Language", "Dennis Ritchie", 256);
    add_book(books, &num_books, "The Art of Computer Programming", "Donald Knuth", 1200);
    add_book(books, &num_books, "The Design and Evolution of C++", "Bjarne Stroustrup", 600);
    add_book(books, &num_books, "The Hitchhiker's Guide to the Galaxy", "Douglas Adams", 384);
    add_book(books, &num_books, "The Lord of the Rings", "J.R.R. Tolkien", 1216);

    print_book_list(books, num_books);

    remove_book(books, &num_books, 2);
    print_book_list(books, num_books);

    search_book(books, num_books, "The C Programming Language");

    return 0;
}