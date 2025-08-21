//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 50
#define AUTHOR_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void addBook(Library* library) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    
    printf("\nEnter Book Title: ");
    fgets(library->books[library->count].title, TITLE_LENGTH, stdin);
    library->books[library->count].title[strcspn(library->books[library->count].title, "\n")] = 0; // Remove newline

    printf("Enter Author: ");
    fgets(library->books[library->count].author, AUTHOR_LENGTH, stdin);
    library->books[library->count].author[strcspn(library->books[library->count].author, "\n")] = 0; // Remove newline

    library->count++;
    printf("Book added successfully!\n");
}

void displayBooks(const Library* library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("\nList of Books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("Book %d: %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void searchBook(const Library* library) {
    if (library->count == 0) {
        printf("No books in the library to search.\n");
        return;
    }

    char searchTitle[TITLE_LENGTH];
    printf("\nEnter Book Title to Search: ");
    fgets(searchTitle, TITLE_LENGTH, stdin);
    searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strcasecmp(library->books[i].title, searchTitle) == 0) {
            printf("Found: %s by %s\n", library->books[i].title, library->books[i].author);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Book not found in the library.\n");
    }
}

void printMenu() {
    printf("\nLibrary Management System\n");
    printf("1. Add Book\n");
    printf("2. Display All Books\n");
    printf("3. Search for a Book\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Library myLibrary = {0};
    int option;

    while (1) {
        printMenu();
        scanf("%d", &option);
        getchar(); // To consume newline from scanf
        
        switch (option) {
            case 1:
                addBook(&myLibrary);
                break;
            case 2:
                displayBooks(&myLibrary);
                break;
            case 3:
                searchBook(&myLibrary);
                break;
            case 4:
                printf("Exiting the program. Bye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}