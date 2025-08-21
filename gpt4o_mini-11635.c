//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: dynamic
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

void displayMenu() {
    printf("E-Book Reader Menu:\n");
    printf("1. Add Book\n");
    printf("2. View Books\n");
    printf("3. Read Book\n");
    printf("4. Exit\n");
}

void addBook(Library *library) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    
    Book *newBook = &library->books[library->count];
    
    printf("Enter Book Title: ");
    fgets(newBook->title, MAX_TITLE_LEN, stdin);
    newBook->title[strcspn(newBook->title, "\n")] = '\0'; // Remove trailing newline

    printf("Enter Author Name: ");
    fgets(newBook->author, MAX_AUTHOR_LEN, stdin);
    newBook->author[strcspn(newBook->author, "\n")] = '\0'; // Remove trailing newline

    printf("Enter Book Content (max %d characters):\n", MAX_CONTENT_LEN);
    fgets(newBook->content, MAX_CONTENT_LEN, stdin);
    newBook->content[strcspn(newBook->content, "\n")] = '\0'; // Remove trailing newline

    library->count++;
    printf("Book added successfully!\n");
}

void viewBooks(Library *library) {
    if (library->count == 0) {
        printf("No books available in the library.\n");
        return;
    }
    
    printf("Books in Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(Library *library) {
    if (library->count == 0) {
        printf("No books available to read.\n");
        return;
    }
    
    int choice;
    printf("Enter the number of the book you want to read: ");
    scanf("%d", &choice);
    getchar(); // Clear newline from input buffer

    if (choice < 1 || choice > library->count) {
        printf("Invalid choice. Please try again.\n");
        return;
    }

    Book *selectedBook = &library->books[choice - 1];
    printf("\n--- Reading '%s' by %s ---\n", selectedBook->title, selectedBook->author);
    printf("%s\n", selectedBook->content);
    printf("--- End of Book ---\n");
}

int main() {
    Library library = { .count = 0 };
    int option;

    while (1) {
        displayMenu();
        printf("Select an option: ");
        scanf("%d", &option);
        getchar(); // Clear newline from input buffer

        switch (option) {
            case 1:
                addBook(&library);
                break;
            case 2:
                viewBooks(&library);
                break;
            case 3:
                readBook(&library);
                break;
            case 4:
                printf("Exiting the E-Book Reader. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}