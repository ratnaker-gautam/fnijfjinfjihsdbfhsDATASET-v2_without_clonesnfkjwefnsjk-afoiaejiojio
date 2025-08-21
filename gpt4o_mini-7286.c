//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to hold the content of a book
typedef struct {
    char title[100];
    char author[100];
    char content[2048];
} Book;

// Function to display the title and author
void displayInfo(Book *book) {
    printf("\nTitle: %s\n", book->title);
    printf("Author: %s\n\n", book->author);
}

// Function to display the content of the book
void displayContent(Book *book) {
    printf("%s\n", book->content);
}

// Function to create a new book with a given title and author
Book createBook(const char *title, const char *author, const char *content) {
    Book newBook;
    strncpy(newBook.title, title, sizeof(newBook.title) - 1);
    strncpy(newBook.author, author, sizeof(newBook.author) - 1);
    strncpy(newBook.content, content, sizeof(newBook.content) - 1);
    return newBook;
}

// Function to read a file and create a book
Book readBookFromFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    Book book;
    fgets(book.title, sizeof(book.title), file);
    fgets(book.author, sizeof(book.author), file);
    fgets(book.content, sizeof(book.content), file);
    
    fclose(file);
    return book;
}

// Interactive menu display
void displayMenu() {
    printf("\n=== Romeo and Juliet Ebook Reader ===\n");
    printf("1. Read a Book\n");
    printf("2. About the Play\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
}

// About the play information
void aboutPlay() {
    printf("\nAbout the Play:\n");
    printf("Romeo and Juliet is a tragedy written by William Shakespeare in the early 1590s.\n");
    printf("The play tells the story of two young star-crossed lovers whose deaths ultimately reconcile their feuding families.\n");
}

// Main function
int main() {
    Book book = createBook("Romeo and Juliet", "William Shakespeare",
        "Two households, both alike in dignity,\n"
        "In fair Verona, where we lay our scene,\n"
        "From ancient grudge break to new mutiny,\n"
        "Where civil blood makes civil hands unclean.\n\n"
        "From forth the fatal loins of these two foes\n"
        "A pair of star-cross’d lovers take their life;\n"
        "Whose misadventur’d piteous overthrows\n"
        "Do with their death bury their parents' strife.\n\n");

    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Consume the newline character
        
        switch (choice) {
            case 1:
                displayInfo(&book);
                displayContent(&book);
                break;
            case 2:
                aboutPlay();
                break;
            case 3:
                printf("Exiting the Ebook Reader. Farewell!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }
}