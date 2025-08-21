//Code Llama-13B DATASET v1.0 Category: Ebook reader ; Style: standalone
/*
 * ebook_reader.c
 *
 *  Created on: 11-Jan-2023
 *      Author: Vamsi Krishna Reddy N
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BOOKS 100
#define MAX_BOOK_NAME_LEN 100
#define MAX_BOOK_AUTHOR_LEN 50
#define MAX_BOOK_PUBLISHER_LEN 50
#define MAX_BOOK_GENRE_LEN 50

// Struct to store book information
typedef struct {
    char name[MAX_BOOK_NAME_LEN];
    char author[MAX_BOOK_AUTHOR_LEN];
    char publisher[MAX_BOOK_PUBLISHER_LEN];
    char genre[MAX_BOOK_GENRE_LEN];
    int pages;
    bool is_favorite;
} Book;

// Function to print the book information
void print_book(Book book) {
    printf("Book Name: %s\n", book.name);
    printf("Author: %s\n", book.author);
    printf("Publisher: %s\n", book.publisher);
    printf("Genre: %s\n", book.genre);
    printf("Pages: %d\n", book.pages);
    printf("Is Favorite: %s\n", book.is_favorite ? "Yes" : "No");
}

// Function to add a book to the library
void add_book(Book *books, int *num_books, Book book) {
    if (*num_books >= MAX_BOOKS) {
        printf("Library is full, cannot add more books.\n");
        return;
    }
    books[*num_books] = book;
    (*num_books)++;
}

// Function to remove a book from the library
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

// Function to search for a book by name
Book *search_book(Book *books, int num_books, char *name) {
    for (int i = 0; i < num_books; i++) {
        if (strcmp(books[i].name, name) == 0) {
            return &books[i];
        }
    }
    return NULL;
}

// Function to sort books by name
void sort_books(Book *books, int num_books) {
    for (int i = 0; i < num_books - 1; i++) {
        for (int j = i + 1; j < num_books; j++) {
            if (strcmp(books[i].name, books[j].name) > 0) {
                Book temp = books[i];
                books[i] = books[j];
                books[j] = temp;
            }
        }
    }
}

int main() {
    Book books[MAX_BOOKS];
    int num_books = 0;

    // Add some books to the library
    add_book(books, &num_books, (Book) { "The Great Gatsby", "F. Scott Fitzgerald", "Charles Scribner's Sons", "Fiction", 248, false });
    add_book(books, &num_books, (Book) { "To Kill a Mockingbird", "Harper Lee", "J. B. Lippincott Company", "Fiction", 288, true });
    add_book(books, &num_books, (Book) { "The Catcher in the Rye", "J.D. Salinger", "Viking Press", "Fiction", 233, false });

    // Search for a book by name
    Book *book = search_book(books, num_books, "The Great Gatsby");
    if (book != NULL) {
        print_book(*book);
    }

    // Sort books by name
    sort_books(books, num_books);

    // Remove a book from the library
    remove_book(books, &num_books, 1);

    // Print all books
    for (int i = 0; i < num_books; i++) {
        print_book(books[i]);
    }

    return 0;
}