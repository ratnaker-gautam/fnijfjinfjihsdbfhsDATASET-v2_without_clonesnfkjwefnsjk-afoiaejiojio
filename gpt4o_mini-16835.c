//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: scalable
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
} EBookLibrary;

void initializeLibrary(EBookLibrary *library) {
    library->count = 0;
}

int addBook(EBookLibrary *library, const char *title, const char *content) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full, cannot add more books.\n");
        return -1;
    }
    strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
    library->count++;
    return 0;
}

void displayBook(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Content:\n%s\n", book->content);
}

void listBooks(const EBookLibrary *library) {
    printf("Available Books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s\n", i + 1, library->books[i].title);
    }
}

void readBook(const EBookLibrary *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    displayBook(&library->books[index]);
}

void saveLibraryToFile(const EBookLibrary *library, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    fwrite(library, sizeof(EBookLibrary), 1, file);
    fclose(file);
    printf("Library saved to %s\n", filename);
}

void loadLibraryFromFile(EBookLibrary *library, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file for reading.\n");
        return;
    }
    fread(library, sizeof(EBookLibrary), 1, file);
    fclose(file);
    printf("Library loaded from %s\n", filename);
}

void showMenu() {
    printf("\nE-Book Reader Menu:\n");
    printf("1. Add Book\n");
    printf("2. List Books\n");
    printf("3. Read Book\n");
    printf("4. Save Library\n");
    printf("5. Load Library\n");
    printf("6. Exit\n");
}

int main() {
    EBookLibrary library;
    initializeLibrary(&library);
    int choice;
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    char filename[100];

    do {
        showMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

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
                printf("Enter book index to read: ");
                int index;
                scanf("%d", &index);
                readBook(&library, index - 1);
                break;

            case 4:
                printf("Enter filename to save library: ");
                scanf("%s", filename);
                saveLibraryToFile(&library, filename);
                break;

            case 5:
                printf("Enter filename to load library: ");
                scanf("%s", filename);
                loadLibraryFromFile(&library, filename);
                break;

            case 6:
                printf("Exiting the program.\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}