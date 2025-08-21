//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A struct to store a book
typedef struct book {
    char *title;
    char *author;
    int num_pages;
} book;

// A function to print a book
void print_book(book *b) {
    printf("Title: %s\n", b->title);
    printf("Author: %s\n", b->author);
    printf("Number of pages: %d\n", b->num_pages);
}

// A function to read a book from a file
book *read_book(char *filename) {
    // Open the file
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    // Read the title
    char *title = malloc(100);
    if (fgets(title, 100, fp) == NULL) {
        perror("Error reading title");
        fclose(fp);
        free(title);
        return NULL;
    }

    // Read the author
    char *author = malloc(100);
    if (fgets(author, 100, fp) == NULL) {
        perror("Error reading author");
        fclose(fp);
        free(title);
        free(author);
        return NULL;
    }

    // Read the number of pages
    int num_pages;
    if (fscanf(fp, "%d", &num_pages) != 1) {
        perror("Error reading number of pages");
        fclose(fp);
        free(title);
        free(author);
        return NULL;
    }

    // Close the file
    fclose(fp);

    // Create a new book
    book *b = malloc(sizeof(book));
    b->title = title;
    b->author = author;
    b->num_pages = num_pages;

    // Return the book
    return b;
}

// A function to free a book
void free_book(book *b) {
    free(b->title);
    free(b->author);
    free(b);
}

// A function to read a line from stdin
char *read_line() {
    char *line = malloc(100);
    if (fgets(line, 100, stdin) == NULL) {
        perror("Error reading line");
        return NULL;
    }

    // Remove the newline character from the end of the line
    line[strlen(line) - 1] = '\0';

    // Return the line
    return line;
}

// A function to print a menu
void print_menu() {
    printf("\n");
    printf("1. Load a book\n");
    printf("2. Print the book\n");
    printf("3. Quit\n");
}

// A function to get a user's choice
int get_choice() {
    int choice;
    printf("Enter your choice: ");
    if (scanf("%d", &choice) != 1) {
        perror("Error getting choice");
        return -1;
    }

    return choice;
}

// The main function
int main() {
    // Print a welcome message
    printf("Welcome to the C Ebook Reader!\n");

    // Initialize the book to NULL
    book *b = NULL;

    // Loop until the user quits
    while (1) {
        // Print the menu
        print_menu();

        // Get the user's choice
        int choice = get_choice();

        // Handle the user's choice
        switch (choice) {
            case 1:
                // Load a book
                char *filename = read_line();
                b = read_book(filename);
                if (b == NULL) {
                    printf("Error loading book\n");
                } else {
                    printf("Book loaded successfully\n");
                }
                break;
            case 2:
                // Print the book
                if (b == NULL) {
                    printf("No book loaded\n");
                } else {
                    print_book(b);
                }
                break;
            case 3:
                // Quit
                printf("Goodbye!\n");
                free_book(b);
                return 0;
            default:
                // Invalid choice
                printf("Invalid choice\n");
        }
    }

    return 0;
}