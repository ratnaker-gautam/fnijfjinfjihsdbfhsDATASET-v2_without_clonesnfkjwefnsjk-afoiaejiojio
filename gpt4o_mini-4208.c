//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct {
    char title[100];
    char author[50];
    int year;
    int is_borrowed;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initialize_library(Library *lib) {
    lib->count = 0;
}

void add_book(Library *lib, char *title, char *author, int year) {
    if (lib->count < MAX_BOOKS) {
        strcpy(lib->books[lib->count].title, title);
        strcpy(lib->books[lib->count].author, author);
        lib->books[lib->count].year = year;
        lib->books[lib->count].is_borrowed = 0;
        lib->count++;
        printf("Book added successfully!\n");
    } else {
        printf("Library is full, cannot add more books.\n");
    }
}

void list_books(Library *lib) {
    printf("Listing all books in the library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("Title: %s, Author: %s, Year: %d, Status: %s\n",
               lib->books[i].title,
               lib->books[i].author,
               lib->books[i].year,
               lib->books[i].is_borrowed ? "Borrowed" : "Available");
    }
}

void borrow_book(Library *lib, char *title) {
    for (int i = 0; i < lib->count; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            if (lib->books[i].is_borrowed) {
                printf("Sorry, the book is currently borrowed.\n");
            } else {
                lib->books[i].is_borrowed = 1;
                printf("You have successfully borrowed the book: %s\n", title);
            }
            return;
        }
    }
    printf("Book not found in the library!\n");
}

void return_book(Library *lib, char *title) {
    for (int i = 0; i < lib->count; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            if (!lib->books[i].is_borrowed) {
                printf("This book was not borrowed!\n");
            } else {
                lib->books[i].is_borrowed = 0;
                printf("Thank you for returning the book: %s\n", title);
            }
            return;
        }
    }
    printf("Book not found in the library!\n");
}

int main() {
    Library library;
    initialize_library(&library);
    
    int choice;
    do {
        printf("\nWelcome to the Library Management System\n");
        printf("1. Add a book\n");
        printf("2. List all books\n");
        printf("3. Borrow a book\n");
        printf("4. Return a book\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        
        scanf("%d", &choice);
        getchar();  // Clear the newline character from the input buffer
        
        switch (choice) {
            case 1: {
                char title[100], author[50];
                int year;
                printf("Enter book title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline
                printf("Enter author name: ");
                fgets(author, sizeof(author), stdin);
                author[strcspn(author, "\n")] = 0;  // Remove newline
                printf("Enter publication year: ");
                scanf("%d", &year);
                add_book(&library, title, author, year);
                break;
            }
            case 2:
                list_books(&library);
                break;
            case 3: {
                char title[100];
                printf("Enter the title of the book to borrow: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline
                borrow_book(&library, title);
                break;
            }
            case 4: {
                char title[100];
                printf("Enter the title of the book to return: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline
                return_book(&library, title);
                break;
            }
            case 5:
                printf("Exiting the program. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 5);
    
    return 0;
}