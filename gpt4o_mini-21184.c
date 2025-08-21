//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_BOOKS 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char *content;  // dynamically allocated content
    size_t content_length; 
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
        Book *book = &library->books[library->count++];
        strncpy(book->title, title, MAX_TITLE_LENGTH);
        strncpy(book->author, author, MAX_AUTHOR_LENGTH);
        
        book->content_length = strlen(content);
        book->content = (char *)malloc(book->content_length + 1);
        strcpy(book->content, content);
    } else {
        printf("Maximum book limit reached!\n");
    }
}

void displayBook(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n\n", book->content);
}

void readBook(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index!\n");
        return;
    }
    displayBook(&library->books[index]);
}

void cleanupLibrary(Library *library) {
    for (int i = 0; i < library->count; i++) {
        free(library->books[i].content);
    }
}

void listBooks(const Library *library) {
    printf("Library contains %d book(s):\n", library->count);
    for (int i = 0; i < library->count; i++) {
        printf("[%d] %s by %s\n", i, library->books[i].title, library->books[i].author);
    }
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);

    addBook(&myLibrary, "The Art of Computer Programming", "Donald E. Knuth", 
            "Volume 1 contains topics on basic concepts of algorithms and data structures.\n");
    addBook(&myLibrary, "Concrete Mathematics", "Donald E. Knuth", 
            "A foundation for computer science, exploring mathematical concepts.\n");
    addBook(&myLibrary, "The Stanford GraphBase", "Donald E. Knuth", 
            "A collection of unique data structures and graph algorithms.\n");

    int choice = 0;
    while (choice != 4) {
        printf("Menu:\n");
        printf("1. List Books\n");
        printf("2. Read Book\n");
        printf("3. Add Book\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        getchar();  // Clear the newline character from the buffer

        switch (choice) {
        case 1:
            listBooks(&myLibrary);
            break;
        case 2: {
            int index;
            printf("Enter book index to read: ");
            scanf("%d", &index);
            readBook(&myLibrary, index);
            break;
        }
        case 3: {
            char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[500];
            printf("Enter book title: ");
            fgets(title, sizeof(title), stdin);
            strtok(title, "\n");  // Remove newline character
            printf("Enter book author: ");
            fgets(author, sizeof(author), stdin);
            strtok(author, "\n");  // Remove newline character
            printf("Enter book content: ");
            fgets(content, sizeof(content), stdin);
            strtok(content, "\n");  // Remove newline character
            addBook(&myLibrary, title, author, content);
            break;
        }
        case 4:
            printf("Exiting the program.\n");
            break;
        default:
            printf("Invalid choice! Please try again.\n");
            break;
        }
    }

    cleanupLibrary(&myLibrary);
    return 0;
}