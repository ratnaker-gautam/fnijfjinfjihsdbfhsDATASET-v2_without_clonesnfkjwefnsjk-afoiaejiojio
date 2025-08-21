//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    int available; // 1 for available, 0 for checked out
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *author) {
    if (lib->count < MAX_BOOKS) {
        strcpy(lib->books[lib->count].title, title);
        strcpy(lib->books[lib->count].author, author);
        lib->books[lib->count].available = 1; // Add as available by default
        lib->count++;
        printf("The book titled '%s' by '%s' has been added to the library.\n", title, author);
    } else {
        printf("The library is full! Unable to add more books.\n");
    }
}

void displayBooks(const Library *lib) {
    if (lib->count == 0) {
        printf("No books in the library. The world has gone silent...\n");
        return;
    }
    
    printf("Books in the Silent Library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d. '%s' by '%s' [%s]\n", 
               i + 1, 
               lib->books[i].title, 
               lib->books[i].author, 
               lib->books[i].available ? "Available" : "Checked Out");
    }
}

void checkOutBook(Library *lib, int bookIndex) {
    if (bookIndex < 0 || bookIndex >= lib->count) {
        printf("Invalid book selection.\n");
        return;
    }
    
    if (lib->books[bookIndex].available) {
        lib->books[bookIndex].available = 0;
        printf("You checked out '%s'. Use it wisely in this desolate world.\n", 
               lib->books[bookIndex].title);
    } else {
        printf("Sorry, '%s' is already checked out. The wasteland is cruel.\n", 
               lib->books[bookIndex].title);
    }
}

void returnBook(Library *lib, int bookIndex) {
    if (bookIndex < 0 || bookIndex >= lib->count) {
        printf("Invalid book selection.\n");
        return;
    }
    
    if (!lib->books[bookIndex].available) {
        lib->books[bookIndex].available = 1;
        printf("Thank you for returning '%s'. The echo of knowledge is restored.\n", 
               lib->books[bookIndex].title);
    } else {
        printf("'%s' was never checked out. The sands of time have played tricks on you.\n", 
               lib->books[bookIndex].title);
    }
}

int main() {
    Library myLibrary;
    initLibrary(&myLibrary);

    int choice, bookIndex;
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];

    while (1) {
        printf("\n--- Wasteland Library Management System ---\n");
        printf("1. Add a book\n");
        printf("2. Display all books\n");
        printf("3. Check out a book\n");
        printf("4. Return a book\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline
        
        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove the newline character
                printf("Enter author's name: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // Remove the newline character
                addBook(&myLibrary, title, author);
                break;
            case 2:
                displayBooks(&myLibrary);
                break;
            case 3:
                printf("Enter the book number to check out: ");
                scanf("%d", &bookIndex);
                checkOutBook(&myLibrary, bookIndex - 1);
                break;
            case 4:
                printf("Enter the book number to return: ");
                scanf("%d", &bookIndex);
                returnBook(&myLibrary, bookIndex - 1);
                break;
            case 5:
                printf("Exiting the library. May you find peace in the wasteland...\n");
                exit(0);
            default:
                printf("Invalid choice. The world around you grows darker with confusion.\n");
        }
    }
    return 0;
}