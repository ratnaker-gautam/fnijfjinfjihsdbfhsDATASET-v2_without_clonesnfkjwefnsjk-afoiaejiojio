//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 100
#define MAX_CONTENT_LEN 1000

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void addBook(Library *library, const char *title, const char *author, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LEN);
        strncpy(library->books[library->count].author, author, MAX_AUTHOR_LEN);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LEN);
        library->count++;
        printf("Book '%s' added to the library!\n", title);
    } else {
        printf("Library is full, cannot add more books.\n");
    }
}

void displayBook(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n", book->content);
}

void readBook(const Library *library) {
    int choice;
    printf("Select a book to read (0 to %d): ", library->count - 1);
    scanf("%d", &choice);
    if (choice >= 0 && choice < library->count) {
        displayBook(&library->books[choice]);
    } else {
        printf("Invalid selection!\n");
    }
}

void listBooks(const Library *library) {
    printf("Books in the library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s by %s\n", i, library->books[i].title, library->books[i].author);
    }
}

void saveLibrary(const Library *library, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file) {
        for (int i = 0; i < library->count; i++) {
            fprintf(file, "%s\n%s\n%s\n", library->books[i].title,
                    library->books[i].author, library->books[i].content);
        }
        fclose(file);
        printf("Library saved to '%s'\n", filename);
    } else {
        printf("Error opening file '%s' for writing!\n", filename);
    }
}

void loadLibrary(Library *library, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file) {
        while (library->count < MAX_BOOKS && 
               fgets(library->books[library->count].title, MAX_TITLE_LEN, file) != NULL) {
            // Remove the newline character from title
            library->books[library->count].title[strcspn(library->books[library->count].title, "\n")] = 0;
            
            fgets(library->books[library->count].author, MAX_AUTHOR_LEN, file);
            library->books[library->count].author[strcspn(library->books[library->count].author, "\n")] = 0;
            
            fgets(library->books[library->count].content, MAX_CONTENT_LEN, file);
            library->books[library->count].content[strcspn(library->books[library->count].content, "\n")] = 0;
            
            library->count++;
        }
        fclose(file);
        printf("Library loaded from '%s'\n", filename);
    } else {
        printf("Error opening file '%s' for reading!\n", filename);
    }
}

int main() {
    Library myLibrary = { .count = 0 };
    int choice;
    char title[MAX_TITLE_LEN], author[MAX_AUTHOR_LEN], content[MAX_CONTENT_LEN];

    while (1) {
        printf("\n--- Ebook Reader ---\n");
        printf("1. Add a Book\n");
        printf("2. List Books\n");
        printf("3. Read a Book\n");
        printf("4. Save Library\n");
        printf("5. Load Library\n");
        printf("0. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter book title: ");
                getchar(); // clear newline
                fgets(title, MAX_TITLE_LEN, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character

                printf("Enter author name: ");
                fgets(author, MAX_AUTHOR_LEN, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline character

                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LEN, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character

                addBook(&myLibrary, title, author, content);
                break;

            case 2:
                listBooks(&myLibrary);
                break;

            case 3:
                readBook(&myLibrary);
                break;

            case 4:
                saveLibrary(&myLibrary, "library.txt");
                break;

            case 5:
                loadLibrary(&myLibrary, "library.txt");
                break;

            case 0:
                printf("Exiting the Ebook Reader... Goodbye!\n");
                return 0;

            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}