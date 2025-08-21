//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_AUTHOR_LENGTH 256
#define MAX_CONTENT_LENGTH 2048
#define MAX_SEARCH_RESULTS 10

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

// Function Prototypes
void addBook(Library* library, const char* title, const char* author, const char* content);
void displayBooks(Library* library);
void searchBooks(Library* library, const char* keyword);
void readBookContent(Book* book);

int main() {
    Library library;
    library.count = 0;
    
    int choice;
    char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[MAX_CONTENT_LENGTH], keyword[MAX_TITLE_LENGTH];

    while (1) {
        printf("Welcome to the Futuristic E-Book Reader!\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Search Book\n");
        printf("4. Read Book\n");
        printf("5. Exit\n");
        printf("Enter your choice (1-5): ");
        scanf("%d", &choice);
        getchar(); // to consume new line character
        
        switch (choice) {
            case 1:
                if (library.count < MAX_BOOKS) {
                    printf("Enter book title: ");
                    fgets(title, sizeof(title), stdin);
                    title[strcspn(title, "\n")] = 0; // Remove newline character

                    printf("Enter author's name: ");
                    fgets(author, sizeof(author), stdin);
                    author[strcspn(author, "\n")] = 0; // Remove newline character

                    printf("Enter book content: ");
                    fgets(content, sizeof(content), stdin);
                    content[strcspn(content, "\n")] = 0; // Remove newline character

                    addBook(&library, title, author, content);
                    printf("Book added successfully!\n");
                } else {
                    printf("Library is full! Cannot add more books.\n");
                }
                break;

            case 2:
                displayBooks(&library);
                break;

            case 3:
                printf("Enter keyword to search: ");
                fgets(keyword, sizeof(keyword), stdin);
                keyword[strcspn(keyword, "\n")] = 0; // Remove newline character

                searchBooks(&library, keyword);
                break;

            case 4:
                printf("Enter title of the book to read: ");
                fgets(title, sizeof(title), stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline character

                for (int i = 0; i < library.count; i++) {
                    if (strcasecmp(library.books[i].title, title) == 0) {
                        readBookContent(&library.books[i]);
                        break;
                    }
                }
                break;

            case 5:
                printf("Exiting the E-Book Reader. Goodbye!\n");
                exit(0);
                break;

            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");
    }
    
    return 0;
}

void addBook(Library* library, const char* title, const char* author, const char* content) {
    strcpy(library->books[library->count].title, title);
    strcpy(library->books[library->count].author, author);
    strcpy(library->books[library->count].content, content);
    library->count++;
}

void displayBooks(Library* library) {
    if (library->count == 0) {
        printf("No books in the library!\n");
        return;
    }
    printf("%-25s | %-25s\n", "Title", "Author");
    printf("---------------------------|---------------------------\n");
    for (int i = 0; i < library->count; i++) {
        printf("%-25s | %-25s\n", library->books[i].title, library->books[i].author);
    }
}

void searchBooks(Library* library, const char* keyword) {
    int found = 0;
    printf("Search results for '%s':\n", keyword);
    for (int i = 0; i < library->count; i++) {
        if (strcasestr(library->books[i].title, keyword) || strcasestr(library->books[i].author, keyword)) {
            printf("Found: %s by %s\n", library->books[i].title, library->books[i].author);
            found++;

            if (found >= MAX_SEARCH_RESULTS) {
                break; // Limit the number of results
            }
        }
    }
    if (found == 0) {
        printf("No books found matching the keyword.\n");
    }
}

void readBookContent(Book* book) {
    printf("\n--- Reading '%s' by %s ---\n", book->title, book->author);
    printf("Content:\n%s\n", book->content);
    printf("-----------------------------\n");
}