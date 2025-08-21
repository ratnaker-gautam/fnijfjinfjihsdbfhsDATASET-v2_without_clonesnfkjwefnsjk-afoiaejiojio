//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(Library *library) {
    if (library->count == 0) {
        printf("No books available in the library.\n");
        return;
    }
    printf("Books available in the library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void readBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book selection!\n");
        return;
    }
    printf("Reading %s...\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

void searchBook(Library *library, const char *keyword) {
    printf("Searching for books containing the keyword: %s\n", keyword);
    for (int i = 0; i < library->count; i++) {
        if (strstr(library->books[i].title, keyword) != NULL) {
            printf("Found: %s\n", library->books[i].title);
        }
    }
}

void menu() {
    printf("\n=== Ebook Reader ===\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Read Book\n");
    printf("4. Search Book\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Library library;
    initializeLibrary(&library);
    int option = -1;

    while (option != 0) {
        menu();
        scanf("%d", &option);
        getchar(); // consume newline character

        switch (option) {
            case 1: {
                char title[MAX_TITLE_LENGTH];
                char content[MAX_CONTENT_LENGTH];

                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline

                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                addBook(&library, title, content);
                break;
            }
            case 2:
                displayBooks(&library);
                break;
            case 3: {
                int bookIndex;
                printf("Enter book number to read: ");
                scanf("%d", &bookIndex);
                readBook(&library, bookIndex - 1); // zero-based index
                break;
            }
            case 4: {
                char keyword[MAX_TITLE_LENGTH];
                printf("Enter keyword to search: ");
                fgets(keyword, MAX_TITLE_LENGTH, stdin);
                keyword[strcspn(keyword, "\n")] = 0; // Remove newline

                searchBook(&library, keyword);
                break;
            }
            case 0:
                printf("Exiting the Ebook Reader... Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}