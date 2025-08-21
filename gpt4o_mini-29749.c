//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE 255
#define MAX_AUTHOR 100
#define MAX_CONTENT 1024
#define MAX_BOOKSHELF 10

typedef struct {
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    char content[MAX_CONTENT];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int totalBooks;
} Bookshelf;

void initializeBookshelf(Bookshelf* shelf) {
    shelf->totalBooks = 0;
}

void addBook(Bookshelf* shelf, const char* title, const char* author, const char* content) {
    if (shelf->totalBooks >= MAX_BOOKS) {
        printf("Bookshelf is full. Cannot add more books.\n");
        return;
    }
    strncpy(shelf->books[shelf->totalBooks].title, title, MAX_TITLE);
    strncpy(shelf->books[shelf->totalBooks].author, author, MAX_AUTHOR);
    strncpy(shelf->books[shelf->totalBooks].content, content, MAX_CONTENT);
    shelf->totalBooks++;
}

void listBooks(const Bookshelf* shelf) {
    if (shelf->totalBooks == 0) {
        printf("No books available.\n");
        return;
    }
    printf("Books available in the bookshelf:\n");
    for (int i = 0; i < shelf->totalBooks; i++) {
        printf("%d. %s by %s\n", i + 1, shelf->books[i].title, shelf->books[i].author);
    }
}

void readBook(const Bookshelf* shelf, int bookIndex) {
    if (bookIndex < 0 || bookIndex >= shelf->totalBooks) {
        printf("Invalid book selection.\n");
        return;
    }
    printf("\nReading '%s' by %s:\n", shelf->books[bookIndex].title, shelf->books[bookIndex].author);
    printf("%s\n", shelf->books[bookIndex].content);
}

void searchBook(Bookshelf* shelf, const char* query) {
    printf("Searching for '%s'...\n", query);
    int found = 0;
    for (int i = 0; i < shelf->totalBooks; i++) {
        if (strstr(shelf->books[i].title, query) || strstr(shelf->books[i].author, query)) {
            printf("Found: %s by %s\n", shelf->books[i].title, shelf->books[i].author);
            found = 1;
        }
    }
    if (!found) {
        printf("No matching books found.\n");
    }
}

void displayMenu() {
    printf("\n--- E-Book Reader Menu ---\n");
    printf("1. Add Book\n");
    printf("2. List Books\n");
    printf("3. Read Book\n");
    printf("4. Search Book\n");
    printf("5. Exit\n");
    printf("--------------------------\n");
}

int main() {
    Bookshelf myBookshelf;
    initializeBookshelf(&myBookshelf);
    int choice;

    addBook(&myBookshelf, "The Catcher in the Rye", "J.D. Salinger", "Content of the book...");
    addBook(&myBookshelf, "To Kill a Mockingbird", "Harper Lee", "Content of another book...");
    
    do {
        displayMenu();
        printf("Your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1: {
                char title[MAX_TITLE];
                char author[MAX_AUTHOR];
                char content[MAX_CONTENT];

                printf("Enter book title: ");
                fgets(title, MAX_TITLE, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline

                printf("Enter author name: ");
                fgets(author, MAX_AUTHOR, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline
                
                printf("Enter book content: ");
                fgets(content, MAX_CONTENT, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                addBook(&myBookshelf, title, author, content);
                break;
            }
            case 2:
                listBooks(&myBookshelf);
                break;
            case 3: {
                int bookIndex;
                listBooks(&myBookshelf);
                printf("Select a book to read (1-%d): ", myBookshelf.totalBooks);
                scanf("%d", &bookIndex);
                readBook(&myBookshelf, bookIndex - 1);
                break;
            }
            case 4: {
                char query[MAX_TITLE];
                printf("Enter title or author to search: ");
                fgets(query, MAX_TITLE, stdin);
                query[strcspn(query, "\n")] = 0; // Remove newline
                searchBook(&myBookshelf, query);
                break;
            }
            case 5:
                printf("Exiting the application. Happy reading!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}