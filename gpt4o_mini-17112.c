//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 50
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
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH - 1);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH - 1);
        library->books[library->count].title[MAX_TITLE_LENGTH - 1] = '\0';  // ensure null-termination
        library->books[library->count].content[MAX_CONTENT_LENGTH - 1] = '\0';
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void listBooks(const Library *library) {
    printf("Available Books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s\n", i + 1, library->books[i].title);
    }
}

void readBook(const Library *library, int index) {
    if (index >= 0 && index < library->count) {
        printf("\nReading '%s':\n\n%s\n", library->books[index].title, library->books[index].content);
    } else {
        printf("Invalid book selection!\n");
    }
}

void configureLibrary(Library *library) {
    int option;
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    while (1) {
        printf("\nLibrary Configuration Menu:\n");
        printf("1. Add a Book\n");
        printf("2. List Books\n");
        printf("3. Read a Book\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &option);
        getchar(); // Consume newline after the number

        switch (option) {
        case 1:
            printf("Enter book title: ");
            fgets(title, sizeof(title), stdin);
            title[strcspn(title, "\n")] = 0;  // Remove the trailing newline
            printf("Enter book content: ");
            fgets(content, sizeof(content), stdin);
            content[strcspn(content, "\n")] = 0;  // Remove the trailing newline
            addBook(library, title, content);
            break;
        case 2:
            listBooks(library);
            break;
        case 3:
            printf("Enter the book number you want to read: ");
            int bookIndex;
            scanf("%d", &bookIndex);
            readBook(library, bookIndex - 1); // -1 to convert to zero-based index
            break;
        case 4:
            printf("Exiting the program.\n");
            return;
        default:
            printf("Invalid option! Please try again.\n");
            break;
        }
    }
}

int main() {
    Library library;
    initializeLibrary(&library);
    configureLibrary(&library);
    return 0;
}