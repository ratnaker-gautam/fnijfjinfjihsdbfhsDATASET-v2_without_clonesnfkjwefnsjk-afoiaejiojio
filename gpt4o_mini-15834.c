//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LEN 100
#define MAX_BOOKS 100
#define MAX_CONTENT_LEN 1000

typedef struct {
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LEN);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LEN);
        library->count++;
        printf("Book '%s' added to the library.\n", title);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void listBooks(Library *library) {
    printf("List of available books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s\n", i + 1, library->books[i].title);
    }
}

void readBook(Library *library, int index) {
    if (index >= 0 && index < library->count) {
        printf("Reading '%s':\n\n%s\n", library->books[index].title, library->books[index].content);
    } else {
        printf("Invalid book index!\n");
    }
}

void importBookFromFile(Library *library, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Failed to open file %s.\n", filename);
        return;
    }

    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];

    while (fgets(title, sizeof(title), file) != NULL) {
        // Remove new line character from title
        title[strcspn(title, "\n")] = 0;

        // Read content
        if (fgets(content, sizeof(content), file) != NULL) {
            content[strcspn(content, "\n")] = 0;
            addBook(library, title, content);
        }
    }
    fclose(file);
}

void exportBooksToFile(Library *library, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Failed to open file %s for writing.\n", filename);
        return;
    }

    for (int i = 0; i < library->count; i++) {
        fprintf(file, "%s\n%s\n", library->books[i].title, library->books[i].content);
    }

    fclose(file);
}

void menu() {
    printf("E-Book Reader\n");
    printf("1. Add Book\n");
    printf("2. List Books\n");
    printf("3. Read Book\n");
    printf("4. Import Books from File\n");
    printf("5. Export Books to File\n");
    printf("6. Exit\n");
}

int main() {
    Library library;
    initLibrary(&library);
    int choice;

    do {
        menu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LEN];
                char content[MAX_CONTENT_LEN];
                printf("Enter book title: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0; // Remove new line
                printf("Enter book content: ");
                fgets(content, sizeof(content), stdin);
                content[strcspn(content, "\n")] = 0; // Remove new line
                addBook(&library, title, content);
                break;
            }
            case 2:
                listBooks(&library);
                break;
            case 3: {
                int index;
                printf("Enter book number to read: ");
                scanf("%d", &index);
                readBook(&library, index - 1);
                break;
            }
            case 4: {
                char filename[100];
                printf("Enter filename to import: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove new line
                importBookFromFile(&library, filename);
                break;
            }
            case 5: {
                char filename[100];
                printf("Enter filename to export: ");
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove new line
                exportBooksToFile(&library, filename);
                break;
            }
            case 6:
                printf("Exiting E-Book Reader. Have a nice day!\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
        }
    } while (choice != 6);

    return 0;
}