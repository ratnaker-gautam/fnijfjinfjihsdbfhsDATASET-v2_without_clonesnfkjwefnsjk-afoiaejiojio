//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 255
#define MAX_AUTHOR_LENGTH 255
#define MAX_CONTENT_LENGTH 1024

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int total_books;
} Library;

void init_library(Library *lib) {
    lib->total_books = 0;
}

void add_book(Library *lib, const char *title, const char *author, const char *content) {
    if (lib->total_books >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    strncpy(lib->books[lib->total_books].title, title, MAX_TITLE_LENGTH);
    strncpy(lib->books[lib->total_books].author, author, MAX_AUTHOR_LENGTH);
    strncpy(lib->books[lib->total_books].content, content, MAX_CONTENT_LENGTH);
    lib->total_books++;
}

void display_book(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n", book->content);
}

void display_library(const Library *lib) {
    printf("\nLibrary contains %d book(s):\n", lib->total_books);
    for (int i = 0; i < lib->total_books; i++) {
        printf("%d. %s by %s\n", i + 1, lib->books[i].title, lib->books[i].author);
    }
}

void read_book(Library *lib) {
    int choice;
    printf("Enter the book number to read (1 - %d): ", lib->total_books);
    scanf("%d", &choice);
    if (choice < 1 || choice > lib->total_books) {
        printf("Invalid choice!\n");
        return;
    }
    
    display_book(&lib->books[choice - 1]);
}

void search_book(const Library *lib) {
    char search_query[MAX_TITLE_LENGTH];
    printf("Enter title or author to search: ");
    getchar(); // Clear the newline character from previous input
    fgets(search_query, MAX_TITLE_LENGTH, stdin);
    search_query[strcspn(search_query, "\n")] = 0; // Remove newline at the end
    
    printf("\nSearch results for '%s':\n", search_query);
    for (int i = 0; i < lib->total_books; i++) {
        if (strcasestr(lib->books[i].title, search_query) || 
            strcasestr(lib->books[i].author, search_query)) {
            display_book(&lib->books[i]);
        }
    }
}

void save_library_to_file(const Library *lib, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        printf("Unable to open file for writing!\n");
        return;
    }
    
    fwrite(lib, sizeof(Library), 1, file);
    fclose(file);
}

void load_library_from_file(Library *lib, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Unable to open file for reading! Starting with an empty library.\n");
        return;
    }
    
    fread(lib, sizeof(Library), 1, file);
    fclose(file);
}

int main() {
    Library my_library;
    init_library(&my_library);
    
    load_library_from_file(&my_library, "library.dat");
    
    int choice;
    do {
        printf("\n--- Ebook Reader ---\n");
        printf("1. Add Book\n");
        printf("2. Read Book\n");
        printf("3. Search Book\n");
        printf("4. Display Library\n");
        printf("5. Save Library\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                char title[MAX_TITLE_LENGTH], author[MAX_AUTHOR_LENGTH], content[MAX_CONTENT_LENGTH];
                printf("Enter book title: ");
                getchar(); // Clear the newline
                fgets(title, MAX_TITLE_LENGTH, stdin);
                title[strcspn(title, "\n")] = 0; // Remove newline at end
                
                printf("Enter book author: ");
                fgets(author, MAX_AUTHOR_LENGTH, stdin);
                author[strcspn(author, "\n")] = 0; // Remove newline at end
                
                printf("Enter book content: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline at end
                
                add_book(&my_library, title, author, content);
                break;
            }
            case 2:
                read_book(&my_library);
                break;
            case 3:
                search_book(&my_library);
                break;
            case 4:
                display_library(&my_library);
                break;
            case 5:
                save_library_to_file(&my_library, "library.dat");
                printf("Library saved successfully.\n");
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        
    } while (choice != 0);
    
    return 0;
}