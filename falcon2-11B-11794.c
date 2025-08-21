//Falcon2-11B DATASET v1.0 Category: Ebook reader ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_LENGTH 1000

// Define structure for a book
struct Book
{
    char title[MAX_LENGTH];
    char author[MAX_LENGTH];
};

// Define a function to read a book
void read_book(struct Book* book)
{
    // Prompt user for book title
    printf("Enter book title: ");
    fgets(book->title, MAX_LENGTH, stdin);
    
    // Prompt user for author name
    printf("Enter author name: ");
    fgets(book->author, MAX_LENGTH, stdin);
}

// Define a function to display a book
void display_book(struct Book* book)
{
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
}

// Define a function to print a list of books
void print_books(struct Book books[100])
{
    int i;
    for(i=0; i<100; i++)
    {
        if(books[i].title[0]!= '\0')
        {
            printf("Book %d: %s - %s\n", i+1, books[i].title, books[i].author);
        }
    }
}

int main()
{
    struct Book books[100];
    int i;
    
    printf("Welcome to the Ebook Reader!\n");
    
    // Read books into the list
    for(i=0; i<100; i++)
    {
        books[i].title[0] = '\0';
        books[i].author[0] = '\0';
    }
    
    for(i=0; i<100; i++)
    {
        read_book(&books[i]);
    }
    
    // Display list of books
    print_books(books);
    
    return 0;
}