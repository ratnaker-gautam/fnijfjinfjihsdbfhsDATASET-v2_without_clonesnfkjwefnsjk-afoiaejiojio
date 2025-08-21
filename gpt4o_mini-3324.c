//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

// Function declarations
void addBook(Library *library);
void displayBooks(Library *library);
void readBook(Library *library);
void saveLibraryToFile(Library *library, const char *filename);
void loadLibraryFromFile(Library *library, const char *filename);
void clearBuffer();

int main() {
    Library library;
    library.count = 0;
    int choice;

    loadLibraryFromFile(&library, "library.dat");

    do {
        printf("\n--- Ebook Reader ---\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Read Book\n");
        printf("4. Save & Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearBuffer();

        switch (choice) {
            case 1:
                addBook(&library);
                break;
            case 2:
                displayBooks(&library);
                break;
            case 3:
                readBook(&library);
                break;
            case 4:
                saveLibraryToFile(&library, "library.dat");
                printf("Library saved. Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}

void addBook(Library *library) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    
    printf("Enter book title: ");
    fgets(library->books[library->count].title, MAX_TITLE_LENGTH, stdin);
    library->books[library->count].title[strcspn(library->books[library->count].title, "\n")] = 0; // Remove newline

    printf("Enter author name: ");
    fgets(library->books[library->count].author, MAX_AUTHOR_LENGTH, stdin);
    library->books[library->count].author[strcspn(library->books[library->count].author, "\n")] = 0; // Remove newline

    printf("Enter book content (max 1000 characters):\n");
    fgets(library->books[library->count].content, MAX_CONTENT, stdin);
    library->books[library->count].content[strcspn(library->books[library->count].content, "\n")] = 0; // Remove newline
        
    library->count++;
    printf("Book added successfully!\n");
}

void displayBooks(Library *library) {
    if (library->count == 0) {
        printf("No books available.\n");
        return;
    }

    printf("\nList of Books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(Library *library) {
    if (library->count == 0) {
        printf("No books available to read.\n");
        return;
    }
    
    int selection;
    printf("Select a book to read (1 to %d): ", library->count);
    scanf("%d", &selection);
    clearBuffer();

    if (selection < 1 || selection > library->count) {
        printf("Invalid selection.\n");
        return;
    }

    printf("\nReading book \"%s\" by %s...\n", library->books[selection - 1].title, library->books[selection - 1].author);
    printf("%s\n", library->books[selection - 1].content);
}

void saveLibraryToFile(Library *library, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Error saving library to file.\n");
        return;
    }
    fwrite(library, sizeof(Library), 1, file);
    fclose(file);
}

void loadLibraryFromFile(Library *library, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (file) {
        fread(library, sizeof(Library), 1, file);
        fclose(file);
    }
}

void clearBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}