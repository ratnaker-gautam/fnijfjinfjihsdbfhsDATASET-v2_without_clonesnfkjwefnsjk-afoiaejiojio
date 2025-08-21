//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 10000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

// Function declarations
void initializeLibrary(Library* library);
void addBook(Library* library);
void listBooks(const Library* library);
void readBook(const Library* library);
void clearInputBuffer(void);

int main() {
    Library library;
    initializeLibrary(&library);
    int choice;

    do {
        printf("\n--- Ebook Reader Menu ---\n");
        printf("1. Add Book\n");
        printf("2. List Books\n");
        printf("3. Read Book\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        clearInputBuffer(); // Clear the newline character left in the buffer

        switch (choice) {
            case 1:
                addBook(&library);
                break;
            case 2:
                listBooks(&library);
                break;
            case 3:
                readBook(&library);
                break;
            case 4:
                printf("Thank you for using the Ebook Reader!\n");
                break;
            default:
                printf("Invalid option! Please choose again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

void initializeLibrary(Library* library) {
    library->count = 0;
}

void addBook(Library* library) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book* book = &library->books[library->count];
    
    printf("Enter the title of the book: ");
    fgets(book->title, MAX_TITLE_LENGTH, stdin);
    book->title[strcspn(book->title, "\n")] = 0; // Remove newline character

    printf("Enter the author of the book: ");
    fgets(book->author, MAX_AUTHOR_LENGTH, stdin);
    book->author[strcspn(book->author, "\n")] = 0; // Remove newline character

    printf("Enter the content of the book (max %d characters):\n", MAX_CONTENT_LENGTH);
    fgets(book->content, MAX_CONTENT_LENGTH, stdin);
    book->content[strcspn(book->content, "\n")] = 0; // Remove newline character

    library->count++;
    printf("Book added successfully!\n");
}

void listBooks(const Library* library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("\n--- List of Books ---\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(const Library* library) {
    int choice;
    listBooks(library);

    if (library->count == 0) {
        return;
    }

    printf("\nEnter the number of the book you want to read: ");
    scanf("%d", &choice);
    clearInputBuffer(); // Clear newline character

    if (choice < 1 || choice > library->count) {
        printf("Invalid choice! Please select a valid book number.\n");
        return;
    }

    Book* selectedBook = &library->books[choice - 1];
    printf("\n--- Reading %s by %s ---\n", selectedBook->title, selectedBook->author);
    printf("%s\n", selectedBook->content);
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}