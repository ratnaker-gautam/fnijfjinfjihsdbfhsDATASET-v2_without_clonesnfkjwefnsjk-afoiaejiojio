//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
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

void initializeLibrary(Library* library) {
    library->count = 0;
}

void addBook(Library* library, const char* title, const char* author, const char* content) {
    if (library->count < MAX_BOOKS) {
        Book* newBook = &library->books[library->count++];
        strncpy(newBook->title, title, MAX_TITLE_LENGTH);
        strncpy(newBook->author, author, MAX_AUTHOR_LENGTH);
        strncpy(newBook->content, content, MAX_CONTENT_LENGTH);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBook(const Book* book) {
    printf("\n---\n");
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n", book->content);
    printf("---\n");
}

void searchBookByTitle(const Library* library, const char* title) {
    for (int i = 0; i < library->count; i++) {
        if (strcmp(library->books[i].title, title) == 0) {
            displayBook(&library->books[i]);
            return;
        }
    }
    printf("Book titled '%s' not found in the library.\n", title);
}

void displayAllBooks(const Library* library) {
    printf("List of Books in the Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void menu(Library* library) {
    while (1) {
        printf("\n--- Ebook Reader Menu ---\n");
        printf("1. Add Book\n");
        printf("2. Search Book by Title\n");
        printf("3. Display All Books\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        int choice;
        scanf("%d", &choice);
        getchar();  // Consume newline character

        if (choice == 1) {
            char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[MAX_CONTENT_LENGTH];
            printf("Enter book title: ");
            fgets(title, MAX_TITLE_LENGTH, stdin);
            title[strcspn(title, "\n")] = '\0';  // Remove newline character
            
            printf("Enter author name: ");
            fgets(author, MAX_AUTHOR_LENGTH, stdin);
            author[strcspn(author, "\n")] = '\0';  // Remove newline character
            
            printf("Enter book content (max 1023 characters): ");
            fgets(content, MAX_CONTENT_LENGTH, stdin);
            content[strcspn(content, "\n")] = '\0';  // Remove newline character
            
            addBook(library, title, author, content);
            printf("Book added successfully!\n");

        } else if (choice == 2) {
            char title[MAX_TITLE_LENGTH];
            printf("Enter the title of the book to search: ");
            fgets(title, MAX_TITLE_LENGTH, stdin);
            title[strcspn(title, "\n")] = '\0';  // Remove newline character
            
            searchBookByTitle(library, title);

        } else if (choice == 3) {
            displayAllBooks(library);

        } else if (choice == 4) {
            printf("Exiting the Ebook Reader...\n");
            break;

        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);
    
    // Sample books to show functionality
    addBook(&myLibrary, "1984", "George Orwell", "It was a bright cold day in April, and the clocks were striking thirteen.");
    addBook(&myLibrary, "The Great Gatsby", "F. Scott Fitzgerald", "In my younger and more vulnerable years my father gave me some advice that I’ve been turning over in my mind ever since.");

    menu(&myLibrary);
    
    return 0;
}