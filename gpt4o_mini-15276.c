//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 256
#define MAX_CONTENT_LEN 1024

typedef struct {
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LEN);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LEN);
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void listBooks(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
    } else {
        printf("Books in the library:\n");
        for (int i = 0; i < library->count; i++) {
            printf("%d: %s\n", i + 1, library->books[i].title);
        }
    }
}

void readBook(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    printf("Reading '%s':\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

void deleteBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    for (int i = index; i < library->count - 1; i++) {
        library->books[i] = library->books[i + 1];
    }
    library->count--;
    printf("Book deleted successfully.\n");
}

void displayMenu() {
    printf("\nE-Book Reader Menu:\n");
    printf("1. Add a Book\n");
    printf("2. List Books\n");
    printf("3. Read a Book\n");
    printf("4. Delete a Book\n");
    printf("5. Exit\n");
}

int main() {
    Library library;
    initializeLibrary(&library);
    int choice;
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
    
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // to consume the newline character after choice input
        
        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LEN, stdin);
                title[strcspn(title, "\n")] = 0; // remove newline character

                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LEN, stdin);
                content[strcspn(content, "\n")] = 0; // remove newline character

                addBook(&library, title, content);
                printf("Book added successfully.\n");
                break;
                
            case 2:
                listBooks(&library);
                break;
                
            case 3:
                printf("Enter book index to read: ");
                int index;
                scanf("%d", &index);
                readBook(&library, index - 1); // to convert to zero-based index
                break;
                
            case 4:
                printf("Enter book index to delete: ");
                scanf("%d", &index);
                deleteBook(&library, index - 1); // to convert to zero-based index
                break;
                
            case 5:
                printf("Exiting the E-book reader. Goodbye!\n");
                exit(0);
                
            default:
                printf("Invalid choice. Please select again.\n");
        }
    }
    return 0;
}