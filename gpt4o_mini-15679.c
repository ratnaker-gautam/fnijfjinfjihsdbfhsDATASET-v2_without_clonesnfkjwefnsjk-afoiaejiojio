//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 50
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 1024
#define BUFFER_SIZE 256

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int totalBooks;
} Library;

void initLibrary(Library *library) {
    library->totalBooks = 0;
}

void addBook(Library *library, const char *title, const char *author, const char *content) {
    if (library->totalBooks < MAX_BOOKS) {
        strncpy(library->books[library->totalBooks].title, title, MAX_TITLE_LENGTH);
        strncpy(library->books[library->totalBooks].author, author, MAX_AUTHOR_LENGTH);
        strncpy(library->books[library->totalBooks].content, content, MAX_CONTENT_LENGTH);
        library->totalBooks++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(const Library *library) {
    if (library->totalBooks == 0) {
        printf("No books in the library.\n");
        return;
    }
    
    printf("\nList of Books:\n");
    for (int i = 0; i < library->totalBooks; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(const Library *library, int bookIndex) {
    if (bookIndex < 0 || bookIndex >= library->totalBooks) {
        printf("Invalid book index!\n");
        return;
    }

    const Book *book = &library->books[bookIndex];
    printf("\nReading '%s' by %s\n\n", book->title, book->author);
    printf("%s\n", book->content);
}

void searchBooks(const Library *library, const char *query) {
    int found = 0;
    printf("\nSearching for books containing: %s\n", query);
    for (int i = 0; i < library->totalBooks; i++) {
        if (strstr(library->books[i].title, query) || strstr(library->books[i].author, query)) {
            printf("Found: %s by %s\n", library->books[i].title, library->books[i].author);
            found = 1;
        }
    }
    if (!found) {
        printf("No books found with the query: '%s'\n", query);
    }
}

void displayMenu() {
    printf("\nEbook Reader Menu:\n");
    printf("1. Add a Book\n");
    printf("2. Display Books\n");
    printf("3. Read a Book\n");
    printf("4. Search for Books\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Library library;
    initLibrary(&library);
    char buffer[BUFFER_SIZE];
    int option, bookIndex;
    
    while (1) {
        displayMenu();
        scanf("%d", &option);
        getchar(); // Consume newline
        
        switch (option) {
            case 1: {
                char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[MAX_CONTENT_LENGTH];
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline
                printf("Enter author name: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = '\0'; // Remove newline
                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                
                addBook(&library, title, author, content);
                printf("Book added successfully!\n");
                break;
            }
            case 2:
                displayBooks(&library);
                break;
            case 3:
                printf("Enter book index to read (1 - %d): ", library.totalBooks);
                scanf("%d", &bookIndex);
                readBook(&library, bookIndex - 1); // Convert to 0-index
                break;
            case 4:
                printf("Enter search query: ");
                fgets(buffer, BUFFER_SIZE, stdin);
                buffer[strcspn(buffer, "\n")] = '\0'; // Remove newline
                searchBooks(&library, buffer);
                break;
            case 5:
                printf("Exiting the Ebook Reader. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    
    return 0;
}