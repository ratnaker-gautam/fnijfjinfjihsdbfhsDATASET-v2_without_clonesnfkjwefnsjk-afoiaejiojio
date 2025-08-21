//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Book structure
typedef struct Book {
    char title[50];
    char author[50];
    int pages;
    char genre[50];
} Book;

// Library structure
typedef struct Library {
    Book books[100];
    int num_books;
} Library;

// Function to add a book to the library
void add_book(Library *library, Book book) {
    library->books[library->num_books] = book;
    library->num_books++;
}

// Function to print the library
void print_library(Library library) {
    for (int i = 0; i < library.num_books; i++) {
        printf("Book %d:\n", i + 1);
        printf("Title: %s\n", library.books[i].title);
        printf("Author: %s\n", library.books[i].author);
        printf("Pages: %d\n", library.books[i].pages);
        printf("Genre: %s\n\n", library.books[i].genre);
    }
}

// Function to search for a book by title
Book *search_book_by_title(Library library, char *title) {
    for (int i = 0; i < library.num_books; i++) {
        if (strcmp(library.books[i].title, title) == 0) {
            return &library.books[i];
        }
    }

    return NULL;
}

// Function to read a book
void read_book(Book book) {
    printf("Reading book: %s\n", book.title);

    // Simulate reading the book by printing the pages
    for (int i = 1; i <= book.pages; i++) {
        printf("Page %d:\n", i);
        printf("Lorem ipsum dolor sit amet, consectetur adipiscing elit. Maecenas eget lacus eget nunc tincidunt laoreet. Curabitur eget orci eget nunc ultricies laoreet. Suspendisse potenti. Maecenas eget lacus eget nunc tincidunt laoreet. Curabitur eget orci eget nunc ultricies laoreet. Suspendisse potenti.\n\n");
    }
}

int main() {
    // Create a library
    Library library;
    library.num_books = 0;

    // Add some books to the library
    Book book1 = {"The Catcher in the Rye", "J.D. Salinger", 277, "Fiction"};
    add_book(&library, book1);
    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 324, "Fiction"};
    add_book(&library, book2);
    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 180, "Fiction"};
    add_book(&library, book3);

    // Print the library
    print_library(library);

    // Search for a book by title
    char title[] = "To Kill a Mockingbird";
    Book *book = search_book_by_title(library, title);

    // If the book was found, read it
    if (book != NULL) {
        read_book(*book);
    } else {
        printf("Book not found.\n");
    }

    return 0;
}