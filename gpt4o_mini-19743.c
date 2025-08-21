//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 100
#define MAX_BUFFER 1024

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char content[MAX_BUFFER];
} Book;

void add_book(Book *library, int *count) {
    if (*count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }
    printf("Enter book title: ");
    fgets(library[*count].title, MAX_TITLE_LEN, stdin);
    strtok(library[*count].title, "\n"); // Remove newline character

    printf("Enter author name: ");
    fgets(library[*count].author, MAX_AUTHOR_LEN, stdin);
    strtok(library[*count].author, "\n"); // Remove newline character

    printf("Enter book content (end with ###):\n");
    char *buffer = library[*count].content;
    while (fgets(buffer, MAX_BUFFER, stdin)) {
        if (strstr(buffer, "###") != NULL) {
            break;
        }
        buffer += strlen(buffer);
    }
    
    (*count)++;
}

void display_books(Book *library, int count) {
    if (count == 0) {
        printf("No books available in the library.\n");
        return;
    }
    
    printf("List of Books:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s by %s\n", i + 1, library[i].title, library[i].author);
    }
}

void read_book(Book *library, int index) {
    printf("\nReading Book: %s by %s\n", library[index].title, library[index].author);
    printf("Content:\n%s\n", library[index].content);
}

void save_library(Book *library, int count, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Error saving library");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n%s\n%s###\n", library[i].title, library[i].author, library[i].content);
    }
    fclose(file);
    printf("Library saved to %s\n", filename);
}

void load_library(Book *library, int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error loading library");
        return;
    }

    while (fgets(library[*count].title, MAX_TITLE_LEN, file) && *count < MAX_BOOKS) {
        strtok(library[*count].title, "\n"); // Remove newline
        fgets(library[*count].author, MAX_AUTHOR_LEN, file);
        strtok(library[*count].author, "\n"); // Remove newline
        char *buffer = library[*count].content;
        while (fgets(buffer, MAX_BUFFER, file)) {
            if (strstr(buffer, "###") != NULL) {
                break;
            }
            buffer += strlen(buffer);
        }
        (*count)++;
    }
    fclose(file);
    printf("Library loaded!\n");
}

int main() {
    Book library[MAX_BOOKS];
    int count = 0;
    int choice;
    const char *filename = "library.txt";

    load_library(library, &count, filename);

    while (1) {
        printf("\nE-Book Reader Menu:\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Read Book\n");
        printf("4. Save Library\n");
        printf("5. Load Library\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character after the number

        switch (choice) {
            case 1:
                add_book(library, &count);
                break;
            case 2:
                display_books(library, count);
                break;
            case 3:
                printf("Enter the book number to read: ");
                int book_number;
                scanf("%d", &book_number);
                getchar(); // Consume the newline character
                if (book_number > 0 && book_number <= count) {
                    read_book(library, book_number - 1);
                } else {
                    printf("Invalid book number!\n");
                }
                break;
            case 4:
                save_library(library, count, filename);
                break;
            case 5:
                load_library(library, &count, filename);
                break;
            case 6:
                printf("Exiting the e-book reader. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
    return 0;
}