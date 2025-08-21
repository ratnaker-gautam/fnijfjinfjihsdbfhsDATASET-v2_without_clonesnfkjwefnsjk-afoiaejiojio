//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_CONTENT_LENGTH 1024

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

// Function to initialize the library
void initLibrary(Library* library) {
    library->count = 0;
}

// Function to add a new book to the library
void addBook(Library* library, const char* title, const char* content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

// Function to list all books in the library
void listBooks(Library* library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }

    printf("Available books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

// Function to read a specific book
void readBook(Library* library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book selection!\n");
        return;
    }

    printf("Reading \"%s\":\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

// Function to save library to a file
void saveLibrary(Library* library, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        printf("Error: Cannot open file for saving.\n");
        return;
    }

    for (int i = 0; i < library->count; i++) {
        fprintf(file, "%s\n", library->books[i].title);
        fprintf(file, "%s\n", library->books[i].content);
    }
    fclose(file);
    printf("Library saved to %s successfully.\n", filename);
}

// Function to load library from a file
void loadLibrary(Library* library, const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Error: Cannot open file for loading.\n");
        return;
    }

    while (!feof(file) && library->count < MAX_BOOKS) {
        fgets(library->books[library->count].title, MAX_TITLE_LENGTH, file);
        library->books[library->count].title[strcspn(library->books[library->count].title, "\n")] = 0;  // Remove newline
        fgets(library->books[library->count].content, MAX_CONTENT_LENGTH, file);
        library->books[library->count].content[strcspn(library->books[library->count].content, "\n")] = 0; // Remove newline
        library->count++;
    }
    fclose(file);
    printf("Library loaded from %s successfully.\n", filename);
}

int main() {
    Library library;
    initLibrary(&library);
    int choice, index;
    char title[MAX_TITLE_LENGTH], content[MAX_CONTENT_LENGTH], filename[256];

    while (1) {
        printf("\n*** E-Book Reader Library ***\n");
        printf("1. Add a book\n");
        printf("2. List books\n");
        printf("3. Read a book\n");
        printf("4. Save library to file\n");
        printf("5. Load library from file\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline

                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline

                addBook(&library, title, content);
                break;

            case 2:
                listBooks(&library);
                break;

            case 3:
                printf("Enter book number to read: ");
                scanf("%d", &index);
                getchar(); // consume newline
                readBook(&library, index - 1);
                break;

            case 4:
                printf("Enter filename to save: ");
                fgets(filename, 256, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                saveLibrary(&library, filename);
                break;

            case 5:
                printf("Enter filename to load: ");
                fgets(filename, 256, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                loadLibrary(&library, filename);
                break;

            case 0:
                printf("Exiting the program.\n");
                exit(0);

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}