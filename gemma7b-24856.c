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
    struct Book* next;
} Book;

Book* insertBook(Book* head)
{
    Book* newBook = (Book*)malloc(sizeof(Book));
    printf("Enter book title: ");
    scanf("%s", newBook->title);
    printf("Enter book author: ");
    scanf("%s", newBook->author);
    printf("Enter book genre: ");
    scanf("%s", newBook->genre);
    printf("Enter book quantity: ");
    scanf("%d", &newBook->quantity);

    newBook->next = NULL;

    if (head == NULL)
    {
        head = newBook;
    }
    else
    {
        head->next = newBook;
    }

    return head;
}

void displayBooks(Book* head)
{
    Book* currentBook = head;

    printf("List of books:\n");
    while (currentBook)
    {
        printf("Title: %s\n", currentBook->title);
        printf("Author: %s\n", currentBook->author);
        printf("Genre: %s\n", currentBook->genre);
        printf("Quantity: %d\n", currentBook->quantity);
        printf("\n");
        currentBook = currentBook->next;
    }
}

int main()
{
    Book* head = NULL;

    printf("Welcome to the Music Library Management System!\n");

    while (1)
    {
        printf("Enter 1 to insert a book, 2 to display books, or 3 to exit: ");
        int choice = scanf(" %d ");

        switch (choice)
        {
            case 1:
                head = insertBook(head);
                break;
            case 2:
                displayBooks(head);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid input.\n");
        }
    }

    return 0;
}