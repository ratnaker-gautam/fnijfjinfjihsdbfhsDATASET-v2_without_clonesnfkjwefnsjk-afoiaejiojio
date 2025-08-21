//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 10000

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
        printf("Library is full, cannot add more books!\n");
        return;
    }
    strcpy(library->books[library->count].title, title);
    strcpy(library->books[library->count].content, content);
    library->count++;
    printf("Book \"%s\" added successfully!\n\n", title);
}

void displayBooks(Library *library) {
    printf("Books in the Library:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s\n", i + 1, library->books[i].title);
    }
    printf("\n");
}

void readBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index!\n\n");
        return;
    }
    printf("Reading \"%s\":\n%s\n", library->books[index].title, library->books[index].content);
}

void searchBooks(Library *library, const char *keyword) {
    printf("Searching for keyword: \"%s\"\n", keyword);
    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strstr(library->books[i].title, keyword) != NULL) {
            printf("Found: %s\n", library->books[i].title);
            found = 1;
        }
    }
    if (!found) {
        printf("No books found with the keyword \"%s\".\n", keyword);
    }
    printf("\n");
}

int main() {
    Library myLibrary;
    initLibrary(&myLibrary);

    addBook(&myLibrary, "The Great Gatsby", "In my younger and more vulnerable years my father gave me some advice that I’ve been turning over in my mind ever since.");
    addBook(&myLibrary, "1984", "It was a bright cold day in April, and the clocks were striking thirteen.");
    addBook(&myLibrary, "To Kill a Mockingbird", "When he was nearly thirteen, my brother Jem got his arm badly broken at the elbow.");
    
    int choice, index;
    char keyword[100];

    do {
        printf("=== E-Book Reader ===\n");
        printf("1. View Books\n");
        printf("2. Read a Book\n");
        printf("3. Search for a Book\n");
        printf("4. Add a Book\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                displayBooks(&myLibrary);
                break;
            case 2:
                printf("Enter the book number to read: ");
                scanf("%d", &index);
                getchar(); // consume newline
                readBook(&myLibrary, index - 1);
                break;
            case 3:
                printf("Enter a keyword to search for: ");
                fgets(keyword, sizeof(keyword), stdin);
                keyword[strcspn(keyword, "\n")] = 0; // remove newline character
                searchBooks(&myLibrary, keyword);
                break;
            case 4:
                {
                    char title[MAX_TITLE_LENGTH], content[MAX_CONTENT_LENGTH];
                    printf("Enter book title: ");
                    fgets(title, sizeof(title), stdin);
                    title[strcspn(title, "\n")] = 0; // remove newline character
                    
                    printf("Enter book content: ");
                    fgets(content, sizeof(content), stdin);
                    content[strcspn(content, "\n")] = 0; // remove newline character
                    
                    addBook(&myLibrary, title, content);
                }
                break;
            case 5:
                printf("Exiting the E-Book Reader. Happy Reading!\n");
                break;
            default:
                printf("Invalid option, please try again.\n\n");
        }
    } while (choice != 5);

    return 0;
}