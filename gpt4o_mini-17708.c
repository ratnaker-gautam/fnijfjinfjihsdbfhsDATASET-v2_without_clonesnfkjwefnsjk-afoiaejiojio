//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: standalone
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

void initLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *author, const char *content) {
    if (library->count < MAX_BOOKS) {
        strcpy(library->books[library->count].title, title);
        strcpy(library->books[library->count].author, author);
        strcpy(library->books[library->count].content, content);
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }
    
    printf("\nLibrary contains the following books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBookContent(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    
    printf("\nReading book: %s by %s\n", library->books[index].title, library->books[index].author);
    printf("Content:\n%s\n", library->books[index].content);
}

void saveLibrary(const Library *library) {
    FILE *file = fopen("library.dat", "wb");
    if (!file) {
        printf("Could not save library data.\n");
        return;
    }
    
    fwrite(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library data saved successfully.\n");
}

void loadLibrary(Library *library) {
    FILE *file = fopen("library.dat", "rb");
    if (!file) {
        printf("No saved library data found, starting with an empty library.\n");
        return;
    }
    
    fread(library, sizeof(Library), 1, file);
    fclose(file);
    printf("Library data loaded successfully.\n");
}

void menu() {
    printf("\n--- E-Book Reader Menu ---\n");
    printf("1. Add a Book\n");
    printf("2. Display Books\n");
    printf("3. Read Book Content\n");
    printf("4. Save Library\n");
    printf("5. Load Library\n");
    printf("6. Exit\n");
}

int main() {
    Library library;
    initLibrary(&library);
    loadLibrary(&library);
    
    int choice;
    do {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Consume newline character
        
        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LENGTH];
                char author[MAX_AUTHOR_LENGTH];
                char content[MAX_CONTENT_LENGTH];
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                strtok(title, "\n");  // Remove trailing newline
                
                printf("Enter book author: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                strtok(author, "\n");  // Remove trailing newline
                
                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                strtok(content, "\n");  // Remove trailing newline

                addBook(&library, title, author, content);
                break;
            }
            case 2:
                displayBooks(&library);
                break;
            case 3: {
                int index;
                printf("Enter index of book to read: ");
                scanf("%d", &index);
                readBookContent(&library, index - 1);
                break;
            }
            case 4:
                saveLibrary(&library);
                break;
            case 5:
                loadLibrary(&library);
                break;
            case 6:
                printf("Exiting E-Book Reader. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}