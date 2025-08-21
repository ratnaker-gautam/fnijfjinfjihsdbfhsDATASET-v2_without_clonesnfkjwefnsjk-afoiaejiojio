//GPT-4o-mini DATASET v1.0 Category: Music Library Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 50
#define AUTHOR_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int isAvailable;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *author) {
    if (lib->count >= MAX_BOOKS) {
        printf("The library is full. Cannot add more books.\n");
        return;
    }
    
    strcpy(lib->books[lib->count].title, title);
    strcpy(lib->books[lib->count].author, author);
    lib->books[lib->count].isAvailable = 1; // Book is available
    lib->count++;
    printf("Added \"%s\" by %s to the library.\n", title, author);
}

void displayBooks(const Library *lib) {
    if (lib->count == 0) {
        printf("The library is barren, there are no books to show.\n");
        return;
    }

    printf("Books in the Library:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d: \"%s\" by %s - %s\n", i + 1, lib->books[i].title, lib->books[i].author,
               lib->books[i].isAvailable ? "Available" : "Checked Out");
    }
}

void checkOutBook(Library *lib, int index) {
    if (index < 1 || index > lib->count) {
        printf("Invalid book index. Cannot checkout.\n");
        return;
    }

    if (!lib->books[index - 1].isAvailable) {
        printf("The book \"%s\" is already checked out.\n", lib->books[index - 1].title);
        return;
    }

    lib->books[index - 1].isAvailable = 0; // Mark as unavailable
    printf("You have checked out \"%s\" by %s.\n", lib->books[index - 1].title, lib->books[index - 1].author);
}

void returnBook(Library *lib, int index) {
    if (index < 1 || index > lib->count) {
        printf("Invalid book index. Cannot return.\n");
        return;
    }

    if (lib->books[index - 1].isAvailable) {
        printf("The book \"%s\" was never checked out.\n", lib->books[index - 1].title);
        return;
    }

    lib->books[index - 1].isAvailable = 1; // Mark as available
    printf("You have returned \"%s\" by %s.\n", lib->books[index - 1].title, lib->books[index - 1].author);
}

void saveLibrary(const Library *lib) {
    FILE *file = fopen("library.txt", "w");
    if (file == NULL) {
        printf("Error: Unable to save the library!\n");
        return;
    }

    for (int i = 0; i < lib->count; i++) {
        fprintf(file, "%s|%s|%d\n", lib->books[i].title, lib->books[i].author, lib->books[i].isAvailable);
    }
    fclose(file);
    printf("Library saved.\n");
}

void loadLibrary(Library *lib) {
    FILE *file = fopen("library.txt", "r");
    if (file == NULL) {
        printf("No library data found, starting fresh.\n");
        return;
    }

    lib->count = 0;
    while (fscanf(file, "%49[^|]|%49[^|]|%d\n", lib->books[lib->count].title, lib->books[lib->count].author, &lib->books[lib->count].isAvailable) != EOF) {
        lib->count++;
    }
    fclose(file);
    printf("Library loaded with %d books.\n", lib->count);
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);
    loadLibrary(&myLibrary);

    int choice, index;
    char title[TITLE_LENGTH], author[AUTHOR_LENGTH];

    while (1) {
        printf("\nPost-Apocalyptic Library Management System\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Check Out Book\n");
        printf("4. Return Book\n");
        printf("5. Save Library\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                scanf(" %[^\n]%*c", title);
                printf("Enter book author: ");
                scanf(" %[^\n]%*c", author);
                addBook(&myLibrary, title, author);
                break;
            case 2:
                displayBooks(&myLibrary);
                break;
            case 3:
                printf("Enter book index to check out: ");
                scanf("%d", &index);
                checkOutBook(&myLibrary, index);
                break;
            case 4:
                printf("Enter book index to return: ");
                scanf("%d", &index);
                returnBook(&myLibrary, index);
                break;
            case 5:
                saveLibrary(&myLibrary);
                break;
            case 6:
                saveLibrary(&myLibrary);
                printf("Exiting the system. May the old books guide you!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
    
    return 0;
}