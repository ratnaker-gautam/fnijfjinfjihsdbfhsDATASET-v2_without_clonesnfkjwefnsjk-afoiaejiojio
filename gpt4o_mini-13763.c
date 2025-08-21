//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_CONTENT_LENGTH 4096
#define FILE_NAME "library.txt"

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

Book library[MAX_BOOKS];
int book_count = 0;

void clear_input_buffer() {
    while (getchar() != '\n');
}

void add_book() {
    if (book_count >= MAX_BOOKS) {
        printf("Library is full. Cannot add more books.\n");
        return;
    }
    
    printf("Enter book title: ");
    fgets(library[book_count].title, MAX_TITLE_LENGTH, stdin);
    library[book_count].title[strcspn(library[book_count].title, "\n")] = '\0'; // Remove newline

    printf("Enter book content: ");
    fgets(library[book_count].content, MAX_CONTENT_LENGTH, stdin);
    library[book_count].content[strcspn(library[book_count].content, "\n")] = '\0'; // Remove newline
    
    printf("Book added: %s\n", library[book_count].title);
    book_count++;
}

void display_book(int index) {
    if (index < 0 || index >= book_count) {
        printf("Invalid book index.\n");
        return;
    }
    
    printf("Title: %s\n", library[index].title);
    printf("Content: %s\n\n", library[index].content);
}

void display_all_books() {
    if (book_count == 0) {
        printf("No books in the library.\n");
        return;
    }
    
    for (int i = 0; i < book_count; i++) {
        printf("%d. %s\n", i + 1, library[i].title);
    }
}

void save_library() {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < book_count; i++) {
        fprintf(file, "%s\n%s\n", library[i].title, library[i].content);
    }
    
    fclose(file);
    printf("Library saved to %s\n", FILE_NAME);
}

void load_library() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) {
        printf("Error opening file for reading.\n");
        return;
    }
    
    while (fgets(library[book_count].title, MAX_TITLE_LENGTH, file) && 
           fgets(library[book_count].content, MAX_CONTENT_LENGTH, file) && 
           book_count < MAX_BOOKS) {
        library[book_count].title[strcspn(library[book_count].title, "\n")] = '\0';
        library[book_count].content[strcspn(library[book_count].content, "\n")] = '\0';
        book_count++;
    }

    fclose(file);
    printf("Library loaded with %d books.\n", book_count);
}

void free_memory() {
    // In this case we don't have dynamically allocated memory, 
    // but this function is a placeholder for potential future use.
}

int main() {
    int choice;

    load_library();

    while (1) {
        printf("\nE-Book Reader Menu:\n");
        printf("1. Add Book\n");
        printf("2. View All Books\n");
        printf("3. View Book Details\n");
        printf("4. Save Library\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        
        scanf("%d", &choice);
        clear_input_buffer(); // Clear the newline from buffer

        switch (choice) {
            case 1:
                add_book();
                break;
            case 2:
                display_all_books();
                break;
            case 3: {
                int index;
                printf("Enter the book number to view (1 to %d): ", book_count);
                scanf("%d", &index);
                clear_input_buffer(); // Clear the newline
                display_book(index - 1);
                break;
            }
            case 4:
                save_library();
                break;
            case 5:
                free_memory();
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }

    return 0;
}