//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_PAGES 100
#define PAGE_SIZE 256

typedef struct {
    char title[50];
    char author[50];
    char content[MAX_PAGES][PAGE_SIZE];
    int total_pages;
} eBook;

eBook library[MAX_BOOKS];
int book_count = 0;

void addBook(char *title, char *author, char *filename) {
    if (book_count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    strcpy(library[book_count].title, title);
    strcpy(library[book_count].author, author);
    
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file: %s\n", filename);
        return;
    }
    
    library[book_count].total_pages = 0;
    while (fgets(library[book_count].content[library[book_count].total_pages], PAGE_SIZE, file) && 
           library[book_count].total_pages < MAX_PAGES) {
        library[book_count].total_pages++;
    }
    
    fclose(file);
    book_count++;
    printf("Book '%s' by %s added to the library.\n", title, author);
}

void displayBook(eBook book) {
    printf("\nTitle: %s\n", book.title);
    printf("Author: %s\n", book.author);
    
    for (int i = 0; i < book.total_pages; i++) {
        printf("Page %d:\n%s\n", i + 1, book.content[i]);
        printf("--------------------\n");
    }
}

void searchTextInBook(eBook book, const char *searchTerm) {
    int found = 0;
    for (int i = 0; i < book.total_pages; i++) {
        if (strstr(book.content[i], searchTerm) != NULL) {
            printf("Found on Page %d: %s\n", i + 1, book.content[i]);
            found = 1;
        }
    }
    if (!found) {
        printf("No occurrences of '%s' found in '%s'.\n", searchTerm, book.title);
    }
}

int main() {
    addBook("The Great Gatsby", "F. Scott Fitzgerald", "great_gatsby.txt");
    addBook("1984", "George Orwell", "1984.txt");
    
    char command[50];
    printf("Welcome to the eBook reader!\n");
    
    while (1) {
        printf("\nEnter command (view/search/exit): ");
        scanf("%s", command);
        
        if (strcmp(command, "view") == 0) {
            int choice;
            printf("Choose a book to view (1-%d): ", book_count);
            scanf("%d", &choice);
            if (choice > 0 && choice <= book_count) {
                displayBook(library[choice - 1]);
            } else {
                printf("Invalid choice!\n");
            }
        } else if (strcmp(command, "search") == 0) {
            int choice;
            char searchTerm[50];
            printf("Choose a book to search (1-%d): ", book_count);
            scanf("%d", &choice);
            if (choice > 0 && choice <= book_count) {
                printf("Enter search term: ");
                scanf("%s", searchTerm);
                searchTextInBook(library[choice - 1], searchTerm);
            } else {
                printf("Invalid choice!\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the eBook reader. Goodbye!\n");
            break;
        } else {
            printf("Unknown command! Please try again.\n");
        }
    }

    return 0;
}