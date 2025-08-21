//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE 256
#define MAX_AUTHOR 256
#define MAX_CONTENT 2048

typedef struct {
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char content[MAX_CONTENT];
} Book;

void displayMenu() {
    printf("\nE-Book Reader\n");
    printf("1. Add Book\n");
    printf("2. View Book\n");
    printf("3. Delete Book\n");
    printf("4. List All Books\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

void addBook(Book books[], int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Book list is full. Cannot add more books.\n");
        return;
    }

    Book newBook;
    printf("Enter book title: ");
    fgets(newBook.title, MAX_TITLE, stdin);
    newBook.title[strcspn(newBook.title, "\n")] = 0; // Remove newline

    printf("Enter author: ");
    fgets(newBook.author, MAX_AUTHOR, stdin);
    newBook.author[strcspn(newBook.author, "\n")] = 0; // Remove newline

    printf("Enter book content (max 2048 chars): \n");
    fgets(newBook.content, MAX_CONTENT, stdin);
    newBook.content[strcspn(newBook.content, "\n")] = 0; // Remove newline

    books[*count] = newBook;
    (*count)++;
    printf("Book added successfully!\n");
}

void viewBook(Book books[], int count) {
    int index;
    printf("Enter book index to view (0 to %d): ", count - 1);
    scanf("%d", &index);
    getchar(); // consume newline

    if (index < 0 || index >= count) {
        printf("Invalid book index.\n");
        return;
    }

    Book selectedBook = books[index];
    printf("\n--- Book Details ---\n");
    printf("Title: %s\n", selectedBook.title);
    printf("Author: %s\n", selectedBook.author);
    printf("Content: %s\n", selectedBook.content);
}

void deleteBook(Book books[], int *count) {
    int index;
    printf("Enter book index to delete (0 to %d): ", *count - 1);
    scanf("%d", &index);
    getchar(); // consume newline

    if (index < 0 || index >= *count) {
        printf("Invalid book index.\n");
        return;
    }

    // Shift books down
    for (int i = index; i < *count - 1; i++) {
        books[i] = books[i + 1];
    }
    (*count)--; // Reduce book count
    printf("Book deleted successfully!\n");
}

void listBooks(Book books[], int count) {
    if (count == 0) {
        printf("No books available.\n");
        return;
    }
    printf("\nAvailable Books:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s by %s\n", i, books[i].title, books[i].author);
    }
}

int main() {
    Book books[MAX_BOOKS];
    int count = 0;
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                addBook(books, &count);
                break;
            case 2:
                viewBook(books, count);
                break;
            case 3:
                deleteBook(books, &count);
                break;
            case 4:
                listBooks(books, count);
                break;
            case 5:
                printf("Exiting E-Book Reader. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}