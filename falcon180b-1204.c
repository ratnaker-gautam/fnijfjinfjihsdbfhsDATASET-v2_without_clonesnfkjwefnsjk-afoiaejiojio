//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_TITLE_LEN 50
#define MAX_AUTHOR_LEN 30
#define MAX_GENRE_LEN 20
#define MAX_ISBN_LEN 20

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char genre[MAX_GENRE_LEN];
    char isbn[MAX_ISBN_LEN];
    int pages;
    float rating;
} Book;

void add_book(Book* books, int num_books, Book new_book) {
    if (num_books < MAX_BOOKS) {
        strcpy(books[num_books].title, new_book.title);
        strcpy(books[num_books].author, new_book.author);
        strcpy(books[num_books].genre, new_book.genre);
        strcpy(books[num_books].isbn, new_book.isbn);
        books[num_books].pages = new_book.pages;
        books[num_books].rating = new_book.rating;
        num_books++;
    } else {
        printf("Sorry, the library is full.\n");
    }
}

void display_books(Book* books, int num_books) {
    if (num_books > 0) {
        printf("Library:\n");
        for (int i = 0; i < num_books; i++) {
            printf("%d. %s by %s (%s) - %d pages - Rating: %.1f\n", i+1,
                    books[i].title, books[i].author, books[i].genre,
                    books[i].pages, books[i].rating);
        }
    } else {
        printf("The library is empty.\n");
    }
}

int main() {
    Book library[MAX_BOOKS];
    int num_books = 0;

    add_book(library, num_books, (Book) {
       .title = "The Great Gatsby",
       .author = "F. Scott Fitzgerald",
       .genre = "Fiction",
       .isbn = "9780743273565",
       .pages = 180,
       .rating = 4.5
    });

    add_book(library, num_books, (Book) {
       .title = "To Kill a Mockingbird",
       .author = "Harper Lee",
       .genre = "Fiction",
       .isbn = "9780060935467",
       .pages = 281,
       .rating = 4.8
    });

    display_books(library, num_books);

    return 0;
}