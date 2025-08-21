//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_CONTENT_LEN 1000

typedef struct {
    char title[MAX_TITLE_LEN];
    char content[MAX_CONTENT_LEN];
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
        strncpy(library->books[library->count].title, title, MAX_TITLE_LEN);
        strncpy(library->books[library->count].content, content, MAX_CONTENT_LEN);
        library->count++;
        printf("Book '%s' added to the library.\n", title);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(Library *library) {
    printf("\nLibrary contains %d book(s):\n", library->count);
    for (int i = 0; i < library->count; i++) {
        printf("%d. %s\n", i + 1, library->books[i].title);
    }
}

void readBook(Library *library, int index) {
    if (index >= 0 && index < library->count) {
        printf("\nReading '%s':\n", library->books[index].title);
        printf("%s\n", library->books[index].content);
    } else {
        printf("Invalid book index.\n");
    }
}

void searchBook(Library *library, const char *query) {
    printf("\nSearching for '%s':\n", query);
    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strstr(library->books[i].title, query) != NULL) {
            printf("Found: %s\n", library->books[i].title);
            found++;
        }
    }
    if (found == 0) {
        printf("No books found matching '%s'.\n", query);
    }
}

int main() {
    Library library;
    initializeLibrary(&library);

    addBook(&library, "The Great Gatsby", "A story about the young and mysterious millionaire Jay Gatsby.");
    addBook(&library, "1984", "A novel that tells the story of a dystopian future under a totalitarian regime.");
    addBook(&library, "To Kill a Mockingbird", "A novel about the serious issues of rape and racial inequality.");
    addBook(&library, "Moby Dick", "The narrative of Captain Ahab's obsessive quest to kill Moby Dick, the giant white sperm whale.");

    int choice, bookIndex;
    char query[MAX_TITLE_LEN];

    do {
        printf("\nE-Book Reader Menu:\n");
        printf("1. Display all books\n");
        printf("2. Read a book by index\n");
        printf("3. Search for a book by title\n");
        printf("4. Exit\n");
        printf("Enter your choice (1-4): ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch (choice) {
            case 1:
                displayBooks(&library);
                break;
            case 2:
                printf("Enter book index to read (1-%d): ", library.count);
                scanf("%d", &bookIndex);
                readBook(&library, bookIndex - 1);
                break;
            case 3:
                printf("Enter title to search: ");
                fgets(query, MAX_TITLE_LEN, stdin);
                query[strcspn(query, "\n")] = 0; // remove newline character
                searchBook(&library, query);
                break;
            case 4:
                printf("Exiting the E-Book Reader. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please select between 1 and 4.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}