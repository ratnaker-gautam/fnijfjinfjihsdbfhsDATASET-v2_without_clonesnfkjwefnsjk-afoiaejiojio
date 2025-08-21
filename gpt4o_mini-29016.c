//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 50
#define AUTHOR_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int year;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book *newBook = &library->books[library->count];

    printf("Enter book title: ");
    fgets(newBook->title, TITLE_LENGTH, stdin);
    newBook->title[strcspn(newBook->title, "\n")] = 0; // Remove newline character

    printf("Enter author name: ");
    fgets(newBook->author, AUTHOR_LENGTH, stdin);
    newBook->author[strcspn(newBook->author, "\n")] = 0; // Remove newline character

    printf("Enter publication year: ");
    scanf("%d", &newBook->year);
    getchar(); // Clear newline left by scanf

    library->count++;
    printf("Book added successfully!\n");
}

void displayBooks(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("\n--- Library Books ---\n");
    for (int i = 0; i < library->count; i++) {
        printf("Book %d:\n", i + 1);
        printf("Title: %s\n", library->books[i].title);
        printf("Author: %s\n", library->books[i].author);
        printf("Year: %d\n", library->books[i].year);
        printf("----------------------\n");
    }
}

void findBook(const Library *library) {
    if (library->count == 0) {
        printf("No books available to search.\n");
        return;
    }

    char searchTitle[TITLE_LENGTH];
    printf("Enter the title of the book to search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline

    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->books[i].title, searchTitle) == 0) {
            printf("Found Book:\n");
            printf("Title: %s\n", library->books[i].title);
            printf("Author: %s\n", library->books[i].author);
            printf("Year: %d\n", library->books[i].year);
            return;
        }
    }
    printf("Book not found in the library.\n");
}

void deleteBook(Library *library) {
    if (library->count == 0) {
        printf("No books available to delete.\n");
        return;
    }

    char deleteTitle[TITLE_LENGTH];
    printf("Enter the title of the book to delete: ");
    fgets(deleteTitle, TITLE_LENGTH, stdin);
    deleteTitle[strcspn(deleteTitle, "\n")] = 0; // Remove newline

    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->books[i].title, deleteTitle) == 0) {
            // Shift books left to overwrite the deleted book
            for (int j = i; j < library->count - 1; j++) {
                library->books[j] = library->books[j + 1];
            }
            library->count--;
            printf("Book deleted successfully!\n");
            return;
        }
    }
    printf("Book not found in the library.\n");
}

void showMenu() {
    printf("\n--- Library Management System ---\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Find Book\n");
    printf("4. Delete Book\n");
    printf("5. Exit\n");
    printf("Select an option: ");
}

int main() {
    Library library;
    initLibrary(&library);
    int choice;

    while (1) {
        showMenu();
        scanf("%d", &choice);
        getchar(); // Clear newline left by scanf

        switch (choice) {
            case 1:
                addBook(&library);
                break;
            case 2:
                displayBooks(&library);
                break;
            case 3:
                findBook(&library);
                break;
            case 4:
                deleteBook(&library);
                break;
            case 5:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}