//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1024
#define MAX_BOOKS 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initLibrary(Library *library) {
    library->count = 0;
}

int addBook(Library *library, const char *title, const char *content) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return -1;
    }
    strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
    library->count++;
    return 0;
}

void displayBooks(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }
    printf("Books in Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s\n", i + 1, library->books[i].title);
    }
}

void readBook(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index!\n");
        return;
    }
    printf("Reading \"%s\":\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

void saveLibrary(const Library *library, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Could not open file %s for writing.\n", filename);
        return;
    }
    fwrite(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library saved to %s\n", filename);
}

void loadLibrary(Library *library, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Could not open file %s for reading.\n", filename);
        return;
    }
    fread(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library loaded from %s\n", filename);
}

void menu() {
    printf("Welcome to the C Ebook Reader!\n");
    printf("1. Add Book\n");
    printf("2. Display Books\n");
    printf("3. Read Book\n");
    printf("4. Save Library\n");
    printf("5. Load Library\n");
    printf("0. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Library library;
    initLibrary(&library);

    int choice;
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    char filename[100];

    while (1) {
        menu();
        scanf("%d", &choice);
        getchar();  // To consume the newline character

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline

                printf("Enter book content (max %d characters):\n", MAX_CONTENT_LENGTH);
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                
                addBook(&library, title, content);
                break;
            case 2:
                displayBooks(&library);
                break;
            case 3:
                printf("Enter book number to read: ");
                int bookNumber;
                scanf("%d", &bookNumber);
                readBook(&library, bookNumber - 1);
                break;
            case 4:
                printf("Enter filename to save library: ");
                scanf("%s", filename);
                saveLibrary(&library, filename);
                break;
            case 5:
                printf("Enter filename to load library: ");
                scanf("%s", filename);
                loadLibrary(&library, filename);
                break;
            case 0:
                printf("Exiting the Ebook Reader. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}