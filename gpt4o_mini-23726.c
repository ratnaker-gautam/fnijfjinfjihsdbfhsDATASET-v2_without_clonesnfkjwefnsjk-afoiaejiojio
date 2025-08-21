//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_CONTENT_LENGTH 2048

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

void addBook(Library *library, const char *title, const char *content) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full, cannot add more books.\n");
        return;
    }
    strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
    library->count++;
    printf("Added book: %s\n", title);
}

void displayBook(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Content: \n%s\n", book->content);
}

void readBook(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    displayBook(&library->books[index]);
}

void listBooks(const Library *library) {
    printf("Library contains %d books:\n", library->count);
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void searchBookByTitle(const Library *library, const char *title) {
    for (int i = 0; i < library->count; i++) {
        if (strncasecmp(library->books[i].title, title, MAX_TITLE_LENGTH) == 0) {
            displayBook(&library->books[i]);
            return;
        }
    }
    printf("The book with title \"%s\" is not found.\n", title);
}

void removeBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    for (int i = index; i < library->count - 1; i++) {
        library->books[i] = library->books[i + 1];
    }
    library->count--;
    printf("Removed book at index %d.\n", index);
}

void saveLibrary(const Library *library, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Cannot open file: %s\n", filename);
        return;
    }
    fwrite(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library saved to %s.\n", filename);
}

void loadLibrary(Library *library, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("Cannot open file: %s\n", filename);
        return;
    }
    fread(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library loaded from %s.\n", filename);
}

int main() {
    Library library;
    initLibrary(&library);

    char command[256];
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int index;

    while (1) {
        printf("\nCommands: add, list, read, search, remove, save, load, exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        strtok(command, "\n"); // Remove newline character

        if (strcmp(command, "add") == 0) {
            printf("Enter title: ");
            fgets(title, sizeof(title), stdin);
            strtok(title, "\n");

            printf("Enter content: ");
            fgets(content, sizeof(content), stdin);
            strtok(content, "\n");

            addBook(&library, title, content);
        } else if (strcmp(command, "list") == 0) {
            listBooks(&library);
        } else if (strcmp(command, "read") == 0) {
            printf("Enter book index: ");
            scanf("%d", &index);
            getchar(); // Clear buffer
            readBook(&library, index - 1);
        } else if (strcmp(command, "search") == 0) {
            printf("Enter title: ");
            fgets(title, sizeof(title), stdin);
            strtok(title, "\n");
            searchBookByTitle(&library, title);
        } else if (strcmp(command, "remove") == 0) {
            printf("Enter book index: ");
            scanf("%d", &index);
            getchar(); // Clear buffer
            removeBook(&library, index - 1);
        } else if (strcmp(command, "save") == 0) {
            saveLibrary(&library, "library.dat");
        } else if (strcmp(command, "load") == 0) {
            loadLibrary(&library, "library.dat");
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }
    return 0;
}