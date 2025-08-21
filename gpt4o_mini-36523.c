//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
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
        strcpy(library->books[library->count].title, title);
        strcpy(library->books[library->count].content, content);
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(const Library *library) {
    printf("Library contains:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void readBook(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Book not found.\n");
        return;
    }
    printf("\nReading '%s':\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

void removeBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Book not found.\n");
        return;
    }
    for (int i = index; i < library->count - 1; i++) {
        library->books[i] = library->books[i + 1];
    }
    library->count--;
    printf("Book removed from the library.\n");
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);

    // Adding some books to the library
    addBook(&myLibrary, "The Great Gatsby", "In my younger and more vulnerable years my father gave me some advice...");
    addBook(&myLibrary, "1984", "It was a bright cold day in April, and the clocks were striking thirteen.");
    addBook(&myLibrary, "Pride and Prejudice", "It is a truth universally acknowledged, that a single man in possession of a good fortune...");

    int choice;
    do {
        printf("\n--- Ebook Reader ---\n");
        printf("1. Display Books\n");
        printf("2. Read Book\n");
        printf("3. Remove Book\n");
        printf("4. Add Book\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear the newline from the input

        switch (choice) {
            case 1:
                displayBooks(&myLibrary);
                break;
            case 2: {
                int bookNumber;
                printf("Enter book number to read: ");
                scanf("%d", &bookNumber);
                readBook(&myLibrary, bookNumber - 1);
                break;
            }
            case 3: {
                int bookNumber;
                printf("Enter book number to remove: ");
                scanf("%d", &bookNumber);
                removeBook(&myLibrary, bookNumber - 1);
                break;
            }
            case 4: {
                char title[MAX_TITLE_LENGTH];
                char content[MAX_CONTENT_LENGTH];

                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0;  // Remove newline

                printf("Enter book content (max %d chars): ", MAX_CONTENT_LENGTH);
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0;  // Remove newline

                addBook(&myLibrary, title, content);
                break;
            }
            case 0:
                printf("Exiting the ebook reader. Happy reading!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}