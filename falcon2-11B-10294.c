//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct ebook {
    char title[100];
    char author[100];
    char genre[50];
    char isbn[13];
};

struct ebook books[] = {
    {"The Great Gatsby", "F. Scott Fitzgerald", "Classic", "9780743273565"},
    {"To Kill a Mockingbird", "Harper Lee", "Classic", "9780061120084"},
    {"1984", "George Orwell", "Dystopian", "9780451524935"},
    {"The Catcher in the Rye", "J.D. Salinger", "Coming-of-age", "9780316769487"},
};

int main() {
    int i;
    char choice;

    printf("Welcome to the Ebook Reader!\n\n");
    printf("1. List all books\n");
    printf("2. Search for a book by title, author, genre, or ISBN\n");
    printf("3. Add a new book\n");
    printf("4. Delete a book\n");
    printf("5. Quit\n\n");
    printf("Enter your choice (1-5): ");
    scanf(" %c", &choice);

    switch (choice) {
        case '1':
            list_all_books();
            break;
        case '2':
            search_book();
            break;
        case '3':
            add_book();
            break;
        case '4':
            delete_book();
            break;
        case '5':
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }

    return 0;
}

void list_all_books() {
    int i;
    printf("Here are all the books in the Ebook Reader:\n");
    for (i = 0; i < sizeof(books) / sizeof(struct ebook); i++) {
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Genre: %s\n", books[i].genre);
        printf("ISBN: %s\n", books[i].isbn);
        printf("\n");
    }
}

void search_book() {
    int i;
    char query[100];

    printf("Enter your search query (e.g. 'To Kill a Mockingbird'): ");
    scanf(" %[^\n]", query);

    for (i = 0; i < sizeof(books) / sizeof(struct ebook); i++) {
        if (strstr(books[i].title, query) ||
            strstr(books[i].author, query) ||
            strstr(books[i].genre, query) ||
            strstr(books[i].isbn, query)) {
            printf("Book found: %s by %s (%s, ISBN: %s)\n",
                books[i].title, books[i].author, books[i].genre, books[i].isbn);
        }
    }
}

void add_book() {
    int i;
    char title[100];
    char author[100];
    char genre[50];
    char isbn[13];

    printf("Enter the title of the book: ");
    scanf(" %[^\n]", title);
    printf("Enter the author of the book: ");
    scanf(" %[^\n]", author);
    printf("Enter the genre of the book: ");
    scanf(" %[^\n]", genre);
    printf("Enter the ISBN of the book: ");
    scanf(" %[^\n]", isbn);

    if (strlen(title) > 0 && strlen(author) > 0 && strlen(genre) > 0 && strlen(isbn) > 0) {
        struct ebook new_book = {
           .title = title,
           .author = author,
           .genre = genre,
           .isbn = isbn,
        };
        books[i] = new_book;
    }
}

void delete_book() {
    int i;
    char query[100];

    printf("Enter the title, author, genre, or ISBN of the book to delete: ");
    scanf(" %[^\n]", query);

    for (i = 0; i < sizeof(books) / sizeof(struct ebook); i++) {
        if (strstr(books[i].title, query) ||
            strstr(books[i].author, query) ||
            strstr(books[i].genre, query) ||
            strstr(books[i].isbn, query)) {
            books[i] = books[sizeof(books) / sizeof(struct ebook) - 1];
            break;
        }
    }
}