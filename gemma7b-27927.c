//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book
{
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(char *title, char *author, int quantity)
{
    Book newBook;
    strcpy(newBook.title, title);
    strcpy(newBook.author, author);
    newBook.quantity = quantity;

    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++)
    {
        if (books[i].quantity == 0)
        {
            books[i] = newBook;
            return;
        }
    }

    printf("Error: No space for new book.\n");
}

void searchBook(char *title)
{
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++)
    {
        if (strcmp(books[i].title, title) == 0)
        {
            printf("Book title: %s\n", books[i].title);
            printf("Book author: %s\n", books[i].author);
            printf("Book quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Book not found.\n");
}

int main()
{
    addBook("The Lord of the Flies", "William Golding", 10);
    addBook("To Kill a Mockingbird", "Harper Lee", 8);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 6);

    searchBook("The Lord of the Flies");

    return 0;
}