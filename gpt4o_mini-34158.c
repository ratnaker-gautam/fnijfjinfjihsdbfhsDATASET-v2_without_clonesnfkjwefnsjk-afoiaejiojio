//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define BUFFER_SIZE 1024

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char *content;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *author, const char *filename) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book *newBook = &library->books[library->count++];
    strncpy(newBook->title, title, MAX_TITLE_LENGTH);
    strncpy(newBook->author, author, MAX_AUTHOR_LENGTH);

    FILE *file = fopen(filename, "r");
    if (file) {
        fseek(file, 0, SEEK_END);
        long length = ftell(file);
        fseek(file, 0, SEEK_SET);
        
        newBook->content = (char *)malloc(length + 1);
        fread(newBook->content, 1, length, file);
        newBook->content[length] = '\0'; // Null terminate
        fclose(file);
    } else {
        printf("Failed to open the file: %s\n", filename);
        newBook->content = NULL;
    }
}

void listBooks(Library *library) {
    printf("=== Available Books ===\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(Library *library) {
    listBooks(library);
    printf("Enter the number of the book you wish to read: ");
    int choice;
    scanf("%d", &choice);
    getchar(); // Consume newline character

    if (choice < 1 || choice > library->count) {
        printf("Invalid choice, please try again.\n");
        return;
    }

    Book *selectedBook = &library->books[choice - 1];
    printf("\n--- Reading: %s by %s ---\n", selectedBook->title, selectedBook->author);
    if (selectedBook->content) {
        printf("%s\n", selectedBook->content);
    } else {
        printf("This book has no content available.\n");
    }
}

void cleanUp(Library *library) {
    for (int i = 0; i < library->count; i++) {
        free(library->books[i].content);
    }
}

int main() {
    Library library;
    initializeLibrary(&library);

    addBook(&library, "A Study in Scarlet", "Arthur Conan Doyle", "book1.txt");
    addBook(&library, "The Sign of the Four", "Arthur Conan Doyle", "book2.txt");

    while (1) {
        printf("\n=== Sherlock Holmes Ebook Reader ===\n");
        printf("1. List Books\n");
        printf("2. Read a Book\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        
        int option;
        scanf("%d", &option);
        getchar(); // Consume newline character

        switch (option) {
            case 1:
                listBooks(&library);
                break;
            case 2:
                readBook(&library);
                break;
            case 3:
                cleanUp(&library);
                printf("Exiting the program. Farewell, dear reader!\n");
                exit(0);
            default:
                printf("Invalid option, please select again.\n");
        }
    }

    return 0;
}