//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 255
#define MAX_AUTHOR_LENGTH 255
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

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *author, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
        strncpy(library->books[library->count].author, author, MAX_AUTHOR_LENGTH);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
        library->count++;
    } else {
        printf("Library is full, cannot add more books.\n");
    }
}

void displayBooks(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }
    printf("Books in the Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBookContent(const Book *book) {
    printf("\nReading \"%s\" by %s:\n", book->title, book->author);
    printf("%s\n", book->content);
}

void menu(Library *library) {
    int choice;
    char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[MAX_CONTENT_LENGTH];

    do {
        printf("\n--- E-Book Reader ---\n");
        printf("1. Add Book\n");
        printf("2. View Books\n");
        printf("3. Read Book\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline from buffer

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline

                printf("Enter author name: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline

                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                addBook(library, title, author, content);
                printf("Book added successfully!\n");
                break;

            case 2:
                displayBooks(library);
                break;

            case 3:
                if (library->count == 0) {
                    printf("No books available to read.\n");
                } else {
                    int bookIndex;
                    printf("Enter the book number to read (1-%d): ", library->count);
                    scanf("%d", &bookIndex);
                    if (bookIndex < 1 || bookIndex > library->count) {
                        printf("Invalid book number.\n");
                    } else {
                        readBookContent(&library->books[bookIndex - 1]);
                    }
                }
                break;

            case 4:
                printf("Exiting the E-Book Reader...\n");
                break;

            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 4);
}

int main() {
    Library library;
    initializeLibrary(&library);
    
    menu(&library);
    
    return 0;
}