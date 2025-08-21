//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: rigorous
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
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH);
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(const Library *library) {
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void readBook(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    printf("\nReading: %s\n\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

void saveLibraryToFile(const Library *library, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }
    fwrite(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library saved to %s\n", filename);
}

void loadLibraryFromFile(Library *library, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file for reading.\n");
        return;
    }
    fread(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library loaded from %s\n", filename);
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear the screen
}

int main() {
    Library library;
    initializeLibrary(&library);

    int choice;
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];

    do {
        clearScreen();
        printf("E-Book Reader\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Read Book\n");
        printf("4. Save to File\n");
        printf("5. Load from File\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Consume newline character

        switch (choice) {
            case 1:
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character

                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline character

                addBook(&library, title, content);
                break;

            case 2:
                printf("Books in Library:\n");
                displayBooks(&library);
                printf("Press Enter to continue...");
                getchar();
                break;

            case 3:
                printf("Enter book index to read (1 - %d): ", library.count);
                int index;
                scanf("%d", &index);
                readBook(&library, index - 1);
                printf("Press Enter to continue...");
                getchar();
                getchar(); // Consume newline after index
                break;

            case 4:
                saveLibraryToFile(&library, "library.dat");
                printf("Press Enter to continue...");
                getchar();
                break;

            case 5:
                loadLibraryFromFile(&library, "library.dat");
                printf("Press Enter to continue...");
                getchar();
                break;

            case 0:
                printf("Exiting the E-Book Reader. Goodbye!\n");
                break;

            default:
                printf("Invalid choice! Please select again.\n");
                printf("Press Enter to continue...");
                getchar();
                break;
        }
    } while (choice != 0);

    return 0;
}