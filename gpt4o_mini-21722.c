//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 100
#define MAX_CONTENT_LEN 2000
#define MAX_BOOKS 50

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *author, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LEN);
        strncpy(library->books[library->count].author, author, MAX_AUTHOR_LEN);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LEN);
        library->count++;
    } else {
        printf("Library is full, cannot add more books.\n");
    }
}

void listBooks(Library *library) {
    printf("=== List of Books ===\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
    printf("=====================\n");
}

void readBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    printf("Reading '%s' by %s\n", library->books[index].title, library->books[index].author);
    printf("Content:\n%s\n", library->books[index].content);
}

void displayMenu() {
    printf("=== E-Book Reader Menu ===\n");
    printf("1. List Books\n");
    printf("2. Read a Book\n");
    printf("3. Add a Book\n");
    printf("4. Exit\n");
    printf("=========================\n");
}

void addNewBook(Library *library) {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];

    printf("Enter title: ");
    getchar(); // swallow newline character
    fgets(title, MAX_TITLE_LEN, stdin);
    title[strcspn(title, "\n")] = 0; // remove newline

    printf("Enter author: ");
    fgets(author, MAX_AUTHOR_LEN, stdin);
    author[strcspn(author, "\n")] = 0; // remove newline

    printf("Enter content (up to 2000 characters): ");
    fgets(content, MAX_CONTENT_LEN, stdin);
    content[strcspn(content, "\n")] = 0; // remove newline

    addBook(library, title, author, content);
    printf("Book added successfully!\n");
}

int main() {
    Library library;
    initializeLibrary(&library);

    int choice;
    
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                listBooks(&library);
                break;
            case 2: {
                int bookIndex;
                printf("Enter the book index to read: ");
                scanf("%d", &bookIndex);
                readBook(&library, bookIndex - 1); // Convert to 0-based index
                break;
            }
            case 3:
                addNewBook(&library);
                break;
            case 4:
                printf("Exiting the E-Book Reader. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}