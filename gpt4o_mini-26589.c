//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE 100
#define MAX_AUTHOR 100

typedef struct {
    char title[MAX_TITLE];
    char author[MAX_AUTHOR];
    int is_available;
} Book;

typedef struct {
    Book collection[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *author) {
    if (lib->count >= MAX_BOOKS) {
        printf("Alas! The library is full, cannot add more books.\n");
        return;
    }
    strcpy(lib->collection[lib->count].title, title);
    strcpy(lib->collection[lib->count].author, author);
    lib->collection[lib->count].is_available = 1; // Available
    lib->count++;
    printf("A new book, '%s' by %s, hath been added to the library!\n", title, author);
}

void displayBooks(const Library *lib) {
    if (lib->count == 0) {
        printf("Oh dear! No books in the library yet.\n");
        return;
    }
    printf("List of books in the library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d. '%s' by %s (%s)\n", i + 1, lib->collection[i].title,
               lib->collection[i].author, lib->collection[i].is_available ? "Available" : "Checked Out");
    }
}

void checkOutBook(Library *lib, int index) {
    if (index < 0 || index >= lib->count) {
        printf("In vain, thou seekest that which does not exist.\n");
        return;
    }

    if (!lib->collection[index].is_available) {
        printf("Alas! The book '%s' is currently not available.\n", lib->collection[index].title);
        return;
    }

    lib->collection[index].is_available = 0; // Mark as checked out
    printf("The book '%s' hath been checked out. Treat it with care!\n", lib->collection[index].title);
}

void returnBook(Library *lib, int index) {
    if (index < 0 || index >= lib->count) {
        printf("In vain, thou seekest that which does not exist.\n");
        return;
    }

    if (lib->collection[index].is_available) {
        printf("The book '%s' is already in the library.\n", lib->collection[index].title);
        return;
    }

    lib->collection[index].is_available = 1; // Mark as available
    printf("The book '%s' hath returned to the library. Welcome back!\n", lib->collection[index].title);
}

void displayMenu() {
    printf("A Library Management System in Verona:\n");
    printf("1. Add a book\n");
    printf("2. Display all books\n");
    printf("3. Check out a book\n");
    printf("4. Return a book\n");
    printf("5. Exit\n");
}

int main() {
    Library lib;
    initializeLibrary(&lib);

    int choice, index;
    char title[MAX_TITLE], author[MAX_AUTHOR];

    while (1) {
        displayMenu();
        printf("Choose thy fate (1-5): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter title of the book: ");
                scanf(" %[^\n]%*c", title);
                printf("Enter author of the book: ");
                scanf(" %[^\n]%*c", author);
                addBook(&lib, title, author);
                break;
            case 2:
                displayBooks(&lib);
                break;
            case 3:
                printf("Enter the index of the book to check out: ");
                scanf("%d", &index);
                checkOutBook(&lib, index - 1);
                break;
            case 4:
                printf("Enter the index of the book to return: ");
                scanf("%d", &index);
                returnBook(&lib, index - 1);
                break;
            case 5:
                printf("Farewell, dear reader! Until we meet again.\n");
                exit(0);
            default:
                printf("What light through yonder window breaks? Choose wisely!\n");
                break;
        }
    }

    return 0;
}