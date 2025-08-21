//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: innovative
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

void initialize_library(Library *library) {
    library->count = 0;
}

void add_book(Library *library, const char *title, const char *content) {
    if (library->count < MAX_BOOKS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH - 1);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LENGTH - 1);
        library->books[library->count].title[MAX_TITLE_LENGTH - 1] = '\0'; // Null terminate
        library->books[library->count].content[MAX_CONTENT_LENGTH - 1] = '\0'; // Null terminate
        library->count++;
    } else {
        printf("Library is full, cannot add more books.\n");
    }
}

void display_books(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }
    printf("Books in the Library:\n");
    for (int i = 0; i < library->count; ++i) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void read_book(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book selection.\n");
        return;
    }
    printf("Reading '%s':\n", library->books[index].title);
    printf("%s\n", library->books[index].content);
}

void display_menu() {
    printf("\nE-Book Reader Menu:\n");
    printf("1. Add Book\n");
    printf("2. View Books\n");
    printf("3. Read Book\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Library library;
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    int option, book_index;

    initialize_library(&library);

    while (1) {
        display_menu();
        scanf("%d", &option);
        getchar(); // To consume the newline after entering option
        switch(option) {
            case 1:
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline

                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                
                add_book(&library, title, content);
                printf("Book added successfully!\n");
                break;

            case 2:
                display_books(&library);
                break;

            case 3:
                printf("Enter the book number to read: ");
                scanf("%d", &book_index);
                getchar(); // To consume the newline
                read_book(&library, book_index - 1); // Adjust for 0 indexing
                break;

            case 4:
                printf("Exiting E-Book Reader. Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    }

    return 0;
}