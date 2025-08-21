//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 255
#define MAX_CONTENT_LENGTH 1024

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *content) {
    if (lib->count < MAX_BOOKS) {
        strncpy(lib->books[lib->count].title, title, MAX_TITLE_LENGTH);
        strncpy(lib->books[lib->count].content, content, MAX_CONTENT_LENGTH);
        lib->count++;
        printf("Book '%s' has been added to the library.\n", title);
    } else {
        printf("The library is full, cannot add more books.\n");
    }
}

void listBooks(const Library *lib) {
    if (lib->count == 0) {
        printf("The library is empty. No books to display.\n");
        return;
    }
    printf("Available Books:\n");
    for (int i = 0; i < lib->count; i++) {
        printf("%d. %s\n", i + 1, lib->books[i].title);
    }
}

void readBook(const Library *lib) {
    int choice;

    listBooks(lib);
    printf("Enter the number of the book you'd like to read: ");
    scanf("%d", &choice);
    getchar(); // Consume newline left by scanf

    if (choice > 0 && choice <= lib->count) {
        printf("\nReading '%s':\n", lib->books[choice - 1].title);
        printf("%s\n", lib->books[choice - 1].content);
    } else {
        printf("Invalid choice. Please try again.\n");
    }
}

void saveLibrary(const Library *lib, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Unable to save library to file.\n");
        return;
    }
    fwrite(lib, sizeof(Library), 1, file);
    fclose(file);
    printf("Library saved to '%s'.\n", filename);
}

void loadLibrary(Library *lib, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Unable to load library from file. It might not exist.\n");
        return;
    }
    fread(lib, sizeof(Library), 1, file);
    fclose(file);
    printf("Library loaded from '%s'.\n", filename);
}

void displayMenu() {
    printf("\n--- Apocalypse E-Book Reader ---\n");
    printf("1. Add New Book\n");
    printf("2. List Books\n");
    printf("3. Read a Book\n");
    printf("4. Save Library\n");
    printf("5. Load Library\n");
    printf("6. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);
    int option;
    
    while (1) {
        displayMenu();
        scanf("%d", &option);
        getchar(); // Consume newline left by scanf
        
        switch (option) {
            case 1: {
                char title[MAX_TITLE_LENGTH];
                char content[MAX_CONTENT_LENGTH];

                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline

                printf("Enter book content (brief, max 1024 chars): ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                
                addBook(&myLibrary, title, content);
                break;
            }
            case 2:
                listBooks(&myLibrary);
                break;
            case 3:
                readBook(&myLibrary);
                break;
            case 4: {
                char filename[30];
                printf("Enter filename to save library: ");
                fgets(filename, 30, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                
                saveLibrary(&myLibrary, filename);
                break;
            }
            case 5: {
                char filename[30];
                printf("Enter filename to load library: ");
                fgets(filename, 30, stdin);
                filename[strcspn(filename, "\n")] = 0; // Remove newline
                
                loadLibrary(&myLibrary, filename);
                break;
            }
            case 6:
                printf("Exiting the E-Book Reader. Stay safe out there!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}