//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: high level of detail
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

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *content) {
    if (lib->count < MAX_BOOKS) {
        strncpy(lib->books[lib->count].title, title, MAX_TITLE_LEN - 1);
        lib->books[lib->count].title[MAX_TITLE_LEN - 1] = '\0'; // Ensure null-termination
        strncpy(lib->books[lib->count].content, content, MAX_CONTENT_LEN - 1);
        lib->books[lib->count].content[MAX_CONTENT_LEN - 1] = '\0'; // Ensure null-termination
        lib->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void viewBooks(Library *lib) {
    for (int i = 0; i < lib->count; i++) {
        printf("Book %d: %s\n", i + 1, lib->books[i].title);
    }
}

void readBook(Library *lib, int index) {
    if (index < 0 || index >= lib->count) {
        printf("Invalid book index!\n");
        return;
    }
    printf("Reading '%s':\n", lib->books[index].title);
    printf("%s\n", lib->books[index].content);
}

void displayMenu() {
    printf("\n--- E-Book Reader Menu ---\n");
    printf("1. Add a Book\n");
    printf("2. View All Books\n");
    printf("3. Read a Book\n");
    printf("4. Exit\n");
    printf("-------------------------\n");
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
    int choice, index;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume newline character

        switch (choice) {
            case 1:
                printf("Enter Book Title: ");
                fgets(title, MAX_TITLE_LEN, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character

                printf("Enter Book Content: ");
                fgets(content, MAX_CONTENT_LEN, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character

                addBook(&myLibrary, title, content);
                printf("Book added successfully!\n");
                break;

            case 2:
                if (myLibrary.count == 0) {
                    printf("No books available in the library.\n");
                } else {
                    viewBooks(&myLibrary);
                }
                break;

            case 3:
                viewBooks(&myLibrary);
                if (myLibrary.count > 0) {
                    printf("Enter Book Number to Read: ");
                    scanf("%d", &index);
                    readBook(&myLibrary, index - 1);
                }
                break;

            case 4:
                printf("Exiting E-Book Reader. Goodbye!\n");
                exit(0);
            
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}