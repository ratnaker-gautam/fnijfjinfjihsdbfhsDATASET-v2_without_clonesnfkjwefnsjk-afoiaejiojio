//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int totalBooks;
} EbookLibrary;

void initializeLibrary(EbookLibrary *library) {
    library->totalBooks = 0;
}

void addBook(EbookLibrary *library, const char *title, const char *author, const char *content) {
    if (library->totalBooks >= MAX_BOOKS) {
        printf("Cannot add more books, library is full!\n");
        return;
    }
    strncpy(library->books[library->totalBooks].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->totalBooks].author, author, MAX_AUTHOR_LENGTH);
    strncpy(library->books[library->totalBooks].content, content, MAX_CONTENT_LENGTH);
    library->totalBooks++;
    printf("Book \"%s\" by %s added to the library!\n", title, author);
}

void listBooks(EbookLibrary *library) {
    if (library->totalBooks == 0) {
        printf("No books in the library yet.\n");
        return;
    }
    printf("Listing all books in the library:\n");
    for (int i = 0; i < library->totalBooks; i++) {
        printf("%d. \"%s\" by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(EbookLibrary *library, int index) {
    if (index < 0 || index >= library->totalBooks) {
        printf("Invalid book selection.\n");
        return;
    }
    Book selectedBook = library->books[index];
    printf("\nReading \"%s\" by %s:\n", selectedBook.title, selectedBook.author);
    printf("%s\n", selectedBook.content);
}

void findBookByTitle(EbookLibrary *library, const char *title) {
    for (int i = 0; i < library->totalBooks; i++) {
        if (strcasecmp(library->books[i].title, title) == 0) {
            printf("Found \"%s\" by %s:\n%s\n", title, library->books[i].author, library->books[i].content);
            return;
        }
    }
    printf("Book titled \"%s\" not found.\n", title);
}

void displayMenu() {
    printf("\nEbook Reader Menu:\n");
    printf("1. Add Book\n");
    printf("2. List Books\n");
    printf("3. Read Book\n");
    printf("4. Find Book by Title\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    EbookLibrary library;
    initializeLibrary(&library);
    
    while (1) {
        displayMenu();
        int choice;
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        if (choice == 1) {
            char title[MAX_TITLE_LENGTH];
            char author[MAX_AUTHOR_LENGTH];
            char content[MAX_CONTENT_LENGTH];

            printf("Enter title: ");
            fgets(title, MAX_TITLE_LENGTH, stdin);
            title[strcspn(title, "\n")] = 0; // Remove newline
            printf("Enter author: ");
            fgets(author, MAX_AUTHOR_LENGTH, stdin);
            author[strcspn(author, "\n")] = 0; // Remove newline
            printf("Enter content (max %d characters):\n", MAX_CONTENT_LENGTH);
            fgets(content, MAX_CONTENT_LENGTH, stdin);
            content[strcspn(content, "\n")] = 0; // Remove newline
            
            addBook(&library, title, author, content);
        } else if (choice == 2) {
            listBooks(&library);
        } else if (choice == 3) {
            int bookNumber;
            printf("Enter book number to read (1 to %d): ", library.totalBooks);
            scanf("%d", &bookNumber);
            readBook(&library, bookNumber - 1);
        } else if (choice == 4) {
            char title[MAX_TITLE_LENGTH];
            printf("Enter the title of the book to find: ");
            fgets(title, MAX_TITLE_LENGTH, stdin);
            title[strcspn(title, "\n")] = 0; // Remove newline
            findBookByTitle(&library, title);
        } else if (choice == 5) {
            printf("Exiting the Ebook Reader.\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }
    return 0;
}