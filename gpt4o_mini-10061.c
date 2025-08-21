//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_AUTHOR_LENGTH 256
#define MAX_CONTENT_LENGTH 2048

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *lib) {
    lib->count = 0;
    printf("Library initialized.\n");
}

int addBook(Library *lib, const char *title, const char *author, const char *content) {
    if (lib->count >= MAX_BOOKS) {
        printf("Library is full, can't add more books.\n");
        return -1;
    }
    strncpy(lib->books[lib->count].title, title, MAX_TITLE_LENGTH);
    strncpy(lib->books[lib->count].author, author, MAX_AUTHOR_LENGTH);
    strncpy(lib->books[lib->count].content, content, MAX_CONTENT_LENGTH);
    lib->count++;
    printf("Book '%s' by '%s' added to the library.\n", title, author);
    return 0;
}

void displayBooks(Library *lib) {
    printf("\nAvailable Books in the Library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d. '%s' by %s\n", i + 1, lib->books[i].title, lib->books[i].author);
    }
}

void readBook(Library *lib, int index) {
    if (index < 0 || index >= lib->count) {
        printf("Invalid book selection.\n");
        return;
    }
    printf("\nReading '%s' by '%s':\n", lib->books[index].title, lib->books[index].author);
    printf("%s\n", lib->books[index].content);
}

void searchBook(Library *lib, const char *title) {
    for (int i = 0; i < lib->count; i++) {
        if (strcasecmp(lib->books[i].title, title) == 0) {
            printf("Book found: '%s' by %s\n", lib->books[i].title, lib->books[i].author);
            printf("%s\n", lib->books[i].content);
            return;
        }
    }
    printf("Book with title '%s' not found in the library.\n", title);
}

void showMenu() {
    printf("\n--- E-Book Reader Menu ---\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Read Book\n");
    printf("4. Search Book\n");
    printf("5. Exit\n");
    printf("--------------------------\n");
}

int main() {
    Library library;
    initializeLibrary(&library);

    int choice;
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int bookIndex;

    while (1) {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to clear the newline character after number input

        switch (choice) {
            case 1:
                printf("Enter title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character

                printf("Enter author: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline character

                printf("Enter content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character

                addBook(&library, title, author, content);
                break;

            case 2:
                displayBooks(&library);
                break;

            case 3:
                printf("Enter the number of the book you want to read: ");
                scanf("%d", &bookIndex);
                readBook(&library, bookIndex - 1);
                break;

            case 4:
                printf("Enter the title of the book to search: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character
                searchBook(&library, title);
                break;

            case 5:
                printf("Exiting the E-Book Reader. Goodbye!\n");
                exit(0);

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}