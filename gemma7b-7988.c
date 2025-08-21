//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the library management system structure
typedef struct LibraryManagementSystem {
    char *title;
    char *author;
    int quantity;
    struct LibraryManagementSystem *next;
} LibraryManagementSystem;

// Function to insert a book into the library
void insertBook(LibraryManagementSystem **head) {
    // Allocate memory for the new book
    LibraryManagementSystem *newBook = (LibraryManagementSystem *)malloc(sizeof(LibraryManagementSystem));

    // Get the book title, author, and quantity
    printf("Enter book title: ");
    newBook->title = malloc(20);
    scanf("%s", newBook->title);

    printf("Enter book author: ");
    newBook->author = malloc(20);
    scanf("%s", newBook->author);

    printf("Enter book quantity: ");
    scanf("%d", &newBook->quantity);

    // Insert the new book into the list
    if (*head == NULL) {
        *head = newBook;
    } else {
        (*head)->next = newBook;
    }
}

// Function to search for a book in the library
void searchBook(LibraryManagementSystem *head) {
    // Get the book title
    char *title = malloc(20);
    printf("Enter book title: ");
    scanf("%s", title);

    // Search for the book
    LibraryManagementSystem *book = head;
    while (book) {
        if (strcmp(book->title, title) == 0) {
            // Display book information
            printf("Book title: %s\n", book->title);
            printf("Book author: %s\n", book->author);
            printf("Book quantity: %d\n", book->quantity);
            break;
        }
        book = book->next;
    }

    // If the book is not found, display an error message
    if (book == NULL) {
        printf("Book not found.\n");
    }
}

// Function to update book quantity
void updateBookQuantity(LibraryManagementSystem *head) {
    // Get the book title
    char *title = malloc(20);
    printf("Enter book title: ");
    scanf("%s", title);

    // Search for the book
    LibraryManagementSystem *book = head;
    while (book) {
        if (strcmp(book->title, title) == 0) {
            // Get the new book quantity
            int newQuantity = 0;
            printf("Enter new book quantity: ");
            scanf("%d", &newQuantity);

            // Update the book quantity
            book->quantity = newQuantity;

            break;
        }
        book = book->next;
    }

    // If the book is not found, display an error message
    if (book == NULL) {
        printf("Book not found.\n");
    }
}

// Function to delete a book from the library
void deleteBook(LibraryManagementSystem *head) {
    // Get the book title
    char *title = malloc(20);
    printf("Enter book title: ");
    scanf("%s", title);

    // Search for the book
    LibraryManagementSystem *book = head;
    LibraryManagementSystem *prevBook = NULL;

    while (book) {
        if (strcmp(book->title, title) == 0) {
            // Delete the book
            if (prevBook) {
                prevBook->next = book->next;
            } else {
                head = book->next;
            }

            free(book->title);
            free(book->author);
            free(book);

            break;
        }
        prevBook = book;
        book = book->next;
    }

    // If the book is not found, display an error message
    if (book == NULL) {
        printf("Book not found.\n");
    }
}

// Main function
int main() {
    // Create a library management system
    LibraryManagementSystem *head = NULL;

    // Insert books into the library
    insertBook(&head);
    insertBook(&head);
    insertBook(&head);

    // Search for a book in the library
    searchBook(head);

    // Update book quantity
    updateBookQuantity(head);

    // Delete a book from the library
    deleteBook(head);

    return 0;
}