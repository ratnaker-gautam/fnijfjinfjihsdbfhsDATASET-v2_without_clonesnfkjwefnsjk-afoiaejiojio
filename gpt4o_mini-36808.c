//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Defining constants for the futuristic eBook reader
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 10000
#define MAX_BOOKS 100

// Struct to hold book information
typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

// List of books
Book library[MAX_BOOKS];
int book_count = 0;

// Function to add a book to the library
void add_book(const char* title, const char* author, const char* content) {
    if (book_count < MAX_BOOKS) {
        strncpy(library[book_count].title, title, MAX_TITLE_LENGTH);
        strncpy(library[book_count].author, author, MAX_AUTHOR_LENGTH);
        strncpy(library[book_count].content, content, MAX_CONTENT_LENGTH);
        book_count++;
        printf("Book '%s' by '%s' has been added to the library.\n", title, author);
    } else {
        printf("Library is full! Can't add more books.\n");
    }
}

// Function to display the library
void display_library() {
    printf("\n--- Library ---\n");
    for (int i = 0; i < book_count; i++) {
        printf("Book %d: '%s' by '%s'\n", i + 1, library[i].title, library[i].author);
    }
    printf("----------------\n");
}

// Function to read a book's content
void read_book(int index) {
    if (index >= 0 && index < book_count) {
        printf("\nReading Book: '%s' by '%s'\n\n", library[index].title, library[index].author);
        printf("%s\n", library[index].content);
        printf("----------------\n");
    } else {
        printf("Invalid book selection.\n");
    }
}

// Function to perform search in library
void search_books(const char* search_term) {
    printf("\nSearching for '%s'...\n", search_term);
    for (int i = 0; i < book_count; i++) {
        if (strstr(library[i].title, search_term) != NULL || 
            strstr(library[i].author, search_term) != NULL) {
            printf("Found: '%s' by '%s'\n", library[i].title, library[i].author);
        }
    }
    printf("----------------\n");
}

// Function to save the library to a file
void save_library(const char* filename) {
    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        for (int i = 0; i < book_count; i++) {
            fprintf(file, "%s|%s|%s\n", library[i].title, library[i].author, library[i].content);
        }
        fclose(file);
        printf("Library saved to '%s'.\n", filename);
    } else {
        printf("Error saving to file '%s'.\n", filename);
    }
}

// Future-shocking welcome function
void welcome() {
    printf("--------------------------------------------------\n");
    printf("  WELCOME TO THE FUTURISTIC EBOOK READER!        \n");
    printf("--------------------------------------------------\n");
    printf("Revolutionizing your reading experience in 2087. \n");
    printf("Discover, read, and explore a universe of books!   \n");
    printf("--------------------------------------------------\n");
}

int main() {
    welcome();
    
    add_book("The Quantum Code", "Jane Doe", 
             "In a world where quantum computing reigns supreme, "
             "a programmer uncovers secrets that could change reality.");
    
    add_book("Artificial Life", "John Smith",
             "Humanity faces the rise of AI and the question of what it means to be alive.");
    
    add_book("Galactic Odyssey", "Zara Nox",
             "Journey through space and time in an epic tale of exploration and adventure.");
    
    int action = 0;
    while (1) {
        printf("\nOptions:\n");
        printf("1. View Library\n");
        printf("2. Read Book\n");
        printf("3. Search Library\n");
        printf("4. Save Library\n");
        printf("5. Exit\n");
        printf("Choose an action (1-5): ");
        scanf("%d", &action);

        switch (action) {
            case 1:
                display_library();
                break;
            case 2: {
                int index;
                printf("Enter book index to read (1-%d): ", book_count);
                scanf("%d", &index);
                read_book(index - 1);
                break;
            }
            case 3: {
                char search_term[MAX_TITLE_LENGTH];
                printf("Enter search term: ");
                scanf(" %[^\n]", search_term);
                search_books(search_term);
                break;
            }
            case 4: {
                char filename[MAX_TITLE_LENGTH];
                printf("Enter filename to save the library (e.g., library.txt): ");
                scanf(" %[^\n]", filename);
                save_library(filename);
                break;
            }
            case 5:
                printf("Exiting the eBook Reader. Happy reading!\n");
                exit(0);
            default:
                printf("Invalid option! Please choose again.\n");
        }
    }
    return 0;
}