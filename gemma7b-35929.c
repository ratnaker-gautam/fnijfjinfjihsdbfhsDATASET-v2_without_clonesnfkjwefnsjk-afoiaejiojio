//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book
{
    char title[50];
    char author[50];
    char genre[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book)
{
    for (int i = 0; i < MAX_BOOKS; i++)
    {
        if (books[i].quantity == 0)
        {
            books[i] = book;
            return;
        }
    }

    printf("Error: No more space for books.\n");
}

void searchBooks(char *title)
{
    for (int i = 0; i < MAX_BOOKS; i++)
    {
        if (strcmp(books[i].title, title) == 0)
        {
            printf("Book: %s by %s (Genre: %s, Quantity: %d)\n", books[i].title, books[i].author, books[i].genre, books[i].quantity);
        }
    }
}

int main()
{
    Book book1 = {"The Lord of the Flies", "William Golding", "Coming-of-age", 5};
    Book book2 = {"To Kill a Mockingbird", "Harper Lee", "Classic", 10};
    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", "Literary fiction", 7};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBooks("The Lord of the Flies");

    return 0;
}