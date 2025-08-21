//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_AUTHOR_LENGTH 256
#define MAX_CONTENT_LENGTH 1024

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int book_count;
} Library;

void init_library(Library *library) {
    library->book_count = 0;
}

int add_book(Library *library, const char *title, const char *author, const char *content) {
    if (library->book_count >= MAX_BOOKS) {
        printf("Library is full. Cannot add more books.\n");
        return -1;
    }
    strncpy(library->books[library->book_count].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->book_count].author, author, MAX_AUTHOR_LENGTH);
    strncpy(library->books[library->book_count].content, content, MAX_CONTENT_LENGTH);
    library->book_count++;
    return 0;
}

void display_book(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n", book->content);
}

void list_books(const Library *library) {
    printf("Library contains %d books:\n", library->book_count);
    for (int i = 0; i < library->book_count; i++) {
        printf("%d. %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void read_book(const Library *library, int index) {
    if (index < 0 || index >= library->book_count) {
        printf("Invalid book index.\n");
        return;
    }
    display_book(&library->books[index]);
}

void search_book_by_title(const Library *library, const char *title) {
    for (int i = 0; i < library->book_count; i++) {
        if (strcasecmp(library->books[i].title, title) == 0) {
            display_book(&library->books[i]);
            return;
        }
    }
    printf("No book found with title: %s\n", title);
}

void search_book_by_author(const Library *library, const char *author) {
    int found = 0;
    for (int i = 0; i < library->book_count; i++) {
        if (strcasecmp(library->books[i].author, author) == 0) {
            display_book(&library->books[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No books found by author: %s\n", author);
    }
}

int main() {
    Library library;
    init_library(&library);

    int choice;
    do {
        printf("\n--- E-Book Reader Menu ---\n");
        printf("1. Add Book\n");
        printf("2. List Books\n");
        printf("3. Read Book\n");
        printf("4. Search by Title\n");
        printf("5. Search by Author\n");
        printf("6. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Clear newline

        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[MAX_CONTENT_LENGTH];
                printf("Enter book title: ");
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = '\0'; // Remove newline
                printf("Enter author name: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = '\0'; // Remove newline
                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // Remove newline
                add_book(&library, title, author, content);
                break;
            }
            case 2:
                list_books(&library);
                break;
            case 3: {
                int read_index;
                printf("Enter book number to read: ");
                scanf("%d", &read_index);
                read_book(&library, read_index - 1);
                break;
            }
            case 4: {
                char search_title[MAX_TITLE_LENGTH];
                printf("Enter title to search: ");
                fgets(search_title, MAX_TITLE_LENGTH, stdin);
                search_title[strcspn(search_title, "\n")] = '\0'; // Remove newline
                search_book_by_title(&library, search_title);
                break;
            }
            case 5: {
                char search_author[MAX_AUTHOR_LENGTH];
                printf("Enter author to search: ");
                fgets(search_author, MAX_AUTHOR_LENGTH, stdin);
                search_author[strcspn(search_author, "\n")] = '\0'; // Remove newline
                search_book_by_author(&library, search_author);
                break;
            }
            case 6:
                printf("Exiting the E-Book Reader. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 6);

    return 0;
}