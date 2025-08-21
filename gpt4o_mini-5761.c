//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100
#define MAX_BOOKS 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int year;
} Book;

typedef struct {
    Book *books[MAX_BOOKS];
    int count;
} Library;

Library *createLibrary() {
    Library *library = (Library *)malloc(sizeof(Library));
    if (library == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    library->count = 0;
    for (int i = 0; i < MAX_BOOKS; i++) {
        library->books[i] = NULL;
    }
    return library;
}

void addBook(Library *library, const char *title, const char *author, int year) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    
    Book *newBook = (Book *)malloc(sizeof(Book));
    if (newBook == NULL) {
        printf("Memory allocation failed for new book\n");
        return;
    }
    
    strncpy(newBook->title, title, TITLE_LENGTH);
    strncpy(newBook->author, author, AUTHOR_LENGTH);
    newBook->year = year;
    
    library->books[library->count] = newBook;
    library->count++;
    printf("Book added: %s by %s (%d)\n", title, author, year);
}

void removeBook(Library *library, const char *title) {
    for (int i = 0; i < library->count; i++) {
        if (library->books[i] != NULL && strcmp(library->books[i]->title, title) == 0) {
            printf("Removing book: %s by %s (%d)\n", library->books[i]->title, library->books[i]->author, library->books[i]->year);
            free(library->books[i]);
            library->books[i] = library->books[library->count - 1]; // Move last book to the removed position
            library->books[library->count - 1] = NULL;
            library->count--;
            return;
        }
    }
    printf("Book not found: %s\n", title);
}

void listBooks(Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }
    
    for (int i = 0; i < library->count; i++) {
        printf("Book %d: %s by %s (%d)\n", i + 1, library->books[i]->title, library->books[i]->author, library->books[i]->year);
    }
}

void freeLibrary(Library *library) {
    for (int i = 0; i < library->count; i++) {
        free(library->books[i]);
    }
    free(library);
}

int main() {
    Library *library = createLibrary();
    int choice;
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int year;

    do {
        printf("\nLibrary Management System\n");
        printf("1. Add Book\n");
        printf("2. Remove Book\n");
        printf("3. List Books\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume newline character

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline
                
                printf("Enter author name: ");
                fgets(author, AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = '\0'; // Remove newline
                
                printf("Enter year of publication: ");
                scanf("%d", &year);
                
                addBook(library, title, author, year);
                break;

            case 2:
                printf("Enter book title to remove: ");
                fgets(title, TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline
                
                removeBook(library, title);
                break;

            case 3:
                listBooks(library);
                break;

            case 4:
                freeLibrary(library);
                printf("Exiting program. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}