//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void addBook(Library* library) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book newBook;
    printf("Enter book title: ");
    fgets(newBook.title, MAX_TITLE_LENGTH, stdin);
    newBook.title[strcspn(newBook.title, "\n")] = 0;  // Remove newline character

    printf("Enter author name: ");
    fgets(newBook.author, MAX_AUTHOR_LENGTH, stdin);
    newBook.author[strcspn(newBook.author, "\n")] = 0;  // Remove newline character

    printf("Enter book content (max %d characters): \n", MAX_CONTENT_LENGTH);
    fgets(newBook.content, MAX_CONTENT_LENGTH, stdin);
    newBook.content[strcspn(newBook.content, "\n")] = 0;  // Remove newline character

    library->books[library->count] = newBook;
    library->count++;
    printf("Book added to the library!\n");
}

void listBooks(const Library* library) {
    if (library->count == 0) {
        printf("No books available in the library.\n");
        return;
    }

    printf("Books in the library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(const Library* library) {
    int bookIndex;
    listBooks(library);
    if (library->count == 0) return;

    printf("Enter the number of the book you want to read: ");
    scanf("%d", &bookIndex);
    getchar();  // Clear newline character from the input buffer

    if (bookIndex < 1 || bookIndex > library->count) {
        printf("Invalid book number.\n");
        return;
    }

    bookIndex--;  // Adjust for zero-based index
    printf("\nReading '%s' by %s:\n", library->books[bookIndex].title, library->books[bookIndex].author);
    printf("%s\n", library->books[bookIndex].content);
}

void saveLibrary(const Library* library, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Failed to open file for writing.\n");
        return;
    }

    fwrite(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library saved to '%s'.\n", filename);
}

void loadLibrary(Library* library, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Failed to open file for reading.\n");
        return;
    }

    fread(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library loaded from '%s'.\n", filename);
}

int main() {
    Library library = { .count = 0 };
    int choice;
    const char* filename = "library.dat";

    loadLibrary(&library, filename);

    do {
        printf("\n--- Ebook Reader ---\n");
        printf("1. Add Book\n");
        printf("2. List Books\n");
        printf("3. Read Book\n");
        printf("4. Save Library\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character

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
                saveLibrary(&library, filename);
                break;
            case 5:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 5);

    return 0;
}