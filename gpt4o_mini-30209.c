//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 100
#define MAX_CONTENT_LEN 10000

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char content[MAX_CONTENT_LEN];
} Book;

Book library[MAX_BOOKS];
int book_count = 0;

void display_main_menu();
void add_book();
void view_book(int index);
void search_book();
void list_books();

int main() {
    int choice;
    while (1) {
        display_main_menu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // to consume newline after number input
        
        switch (choice) {
            case 1:
                add_book();
                break;
            case 2:
                list_books();
                break;
            case 3:
                search_book();
                break;
            case 0:
                printf("Exiting the eBook reader. Goodbye!\n");
                exit(0);
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}

void display_main_menu() {
    printf("\n--- eBook Reader Menu ---\n");
    printf("1. Add a new book\n");
    printf("2. List all books\n");
    printf("3. Search for a book\n");
    printf("0. Exit\n");
}

void add_book() {
    if (book_count >= MAX_BOOKS) {
        printf("Cannot add more books. Library is full!\n");
        return;
    }
    
    Book new_book;
    
    printf("Enter the book title: ");
    fgets(new_book.title, MAX_TITLE_LEN, stdin);
    new_book.title[strcspn(new_book.title, "\n")] = '\0'; // remove newline
    
    printf("Enter the author name: ");
    fgets(new_book.author, MAX_AUTHOR_LEN, stdin);
    new_book.author[strcspn(new_book.author, "\n")] = '\0'; // remove newline
    
    printf("Enter the book content (end with a blank line):\n");
    char buffer[256];
    new_book.content[0] = '\0'; // Initialize content to empty string
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "\n") == 0) break; // End input on a blank line
        strncat(new_book.content, buffer, MAX_CONTENT_LEN - strlen(new_book.content) - 1);
    }
    
    library[book_count++] = new_book;
    printf("Book added successfully!\n");
}

void list_books() {
    if (book_count == 0) {
        printf("No books available in the library.\n");
    } else {
        printf("\n--- List of Books ---\n");
        for (int i = 0; i < book_count; i++) {
            printf("%d. %s by %s\n", i + 1, library[i].title, library[i].author);
        }
    }
}

void search_book() {
    char search_title[MAX_TITLE_LEN];
    printf("Enter the title of the book to search: ");
    fgets(search_title, MAX_TITLE_LEN, stdin);
    search_title[strcspn(search_title, "\n")] = '\0'; // remove newline
    
    for (int i = 0; i < book_count; i++) {
        if (strcasecmp(search_title, library[i].title) == 0) {
            view_book(i);
            return;
        }
    }
    printf("No book found with the title '%s'.\n", search_title);
}

void view_book(int index) {
    printf("\n--- Book Details ---\n");
    printf("Title: %s\n", library[index].title);
    printf("Author: %s\n", library[index].author);
    printf("Content:\n%s\n", library[index].content);
    printf("--- End of Book ---\n");
    printf("Press Enter to continue...");
    getchar(); // Wait for user to press Enter
}