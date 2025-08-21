//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TITLE_LENGTH 100
#define MAX_DESC_LENGTH 500
#define MAX_BOOKS 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_TITLE_LENGTH];
    char description[MAX_DESC_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *author, const char *description) {
    if (lib->count < MAX_BOOKS) {
        strncpy(lib->books[lib->count].title, title, MAX_TITLE_LENGTH);
        strncpy(lib->books[lib->count].author, author, MAX_TITLE_LENGTH);
        strncpy(lib->books[lib->count].description, description, MAX_DESC_LENGTH);
        lib->count++;
        printf("Book '%s' added successfully!\n", title);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(const Library *lib) {
    if (lib->count == 0) {
        printf("No books in the library.\n");
        return;
    }
    for (int i = 0; i < lib->count; i++) {
        printf("Book %d:\n", i + 1);
        printf("  Title: %s\n", lib->books[i].title);
        printf("  Author: %s\n", lib->books[i].author);
        printf("  Description: %s\n\n", lib->books[i].description);
    }
}

void searchByTitle(const Library *lib, const char *title) {
    for (int i = 0; i < lib->count; i++) {
        if (strcasecmp(lib->books[i].title, title) == 0) {
            printf("Book found:\n");
            printf("  Title: %s\n", lib->books[i].title);
            printf("  Author: %s\n", lib->books[i].author);
            printf("  Description: %s\n", lib->books[i].description);
            return;
        }
    }
    printf("No book found with title '%s'.\n", title);
}

void displayMenu() {
    printf("\n--- Ebook Reader Menu ---\n");
    printf("1. Add Book\n");
    printf("2. Display All Books\n");
    printf("3. Search Book by Title\n");
    printf("4. Exit\n");
    printf("----------------------------\n");
    printf("Choose an option: ");
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);

    int choice;
    char title[MAX_TITLE_LENGTH];
    char author[MAX_TITLE_LENGTH];
    char description[MAX_DESC_LENGTH];

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // To consume the newline character from scanf

        switch (choice) {
            case 1:
                printf("Enter title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character

                printf("Enter author: ");
                fgets(author, MAX_TITLE_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline character

                printf("Enter description: ");
                fgets(description, MAX_DESC_LENGTH, stdin);
                description[strcspn(description, "\n")] = 0; // Remove newline character

                addBook(&myLibrary, title, author, description);
                break;
            case 2:
                displayBooks(&myLibrary);
                break;
            case 3:
                printf("Enter title to search: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character
                searchByTitle(&myLibrary, title);
                break;
            case 4:
                printf("Exiting the program. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }

    return 0;
}