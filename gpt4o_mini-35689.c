//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_AUTHOR_LENGTH 256
#define MAX_CONTENT_LENGTH 1024

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library* lib) {
    lib->count = 0;
}

void addBook(Library* lib, const char* title, const char* author, const char* content) {
    if (lib->count >= MAX_BOOKS) {
        printf("Library is full, cannot add more books.\n");
        return;
    }
    strncpy(lib->books[lib->count].title, title, MAX_TITLE_LENGTH);
    strncpy(lib->books[lib->count].author, author, MAX_AUTHOR_LENGTH);
    strncpy(lib->books[lib->count].content, content, MAX_CONTENT_LENGTH);
    lib->count++;
}

void listBooks(const Library* lib) {
    if (lib->count == 0) {
        printf("No books available in the library.\n");
        return;
    }
    printf("Available Books:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d. %s by %s\n", i + 1, lib->books[i].title, lib->books[i].author);
    }
}

void readBook(const Library* lib, int index) {
    if (index < 0 || index >= lib->count) {
        printf("Invalid book selection.\n");
        return;
    }
    const Book* book = &lib->books[index];
    printf("Reading '%s' by %s:\n", book->title, book->author);
    printf("%s\n", book->content);
}

void searchBookByTitle(const Library* lib, const char* title) {
    for (int i = 0; i < lib->count; i++) {
        if (strcasecmp(lib->books[i].title, title) == 0) {
            readBook(lib, i);
            return;
        }
    }
    printf("Book titled '%s' not found in the library.\n", title);
}

void menu() {
    printf("\n=== E-book Reader ===\n");
    printf("1. Add Book\n");
    printf("2. List Books\n");
    printf("3. Read Book\n");
    printf("4. Search Book by Title\n");
    printf("5. Exit\n");
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);

    while (1) {
        menu();
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);
        getchar(); // Clear newline character left in buffer

        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LENGTH];
                char author[MAX_AUTHOR_LENGTH];
                char content[MAX_CONTENT_LENGTH];

                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character
                printf("Enter book author: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline character
                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character

                addBook(&myLibrary, title, author, content);
                break;
            }
            case 2:
                listBooks(&myLibrary);
                break;
            case 3: {
                int bookNumber;
                printf("Enter the book number to read: ");
                scanf("%d", &bookNumber);
                getchar(); // Clear newline character
                readBook(&myLibrary, bookNumber - 1);
                break;
            }
            case 4: {
                char searchTitle[MAX_TITLE_LENGTH];
                printf("Enter the title of the book to search: ");
                fgets(searchTitle, MAX_TITLE_LENGTH, stdin);
                searchTitle[strcspn(searchTitle, "\n")] = 0; // Remove newline character
                searchBookByTitle(&myLibrary, searchTitle);
                break;
            }
            case 5:
                printf("Exiting the E-book Reader. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}