//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom structure for eBook information
typedef struct {
    char title[100];
    char author[50];
    int pages;
    int currentPage;
} eBook;

// Function declarations
void displayMenu();
void readBookContent(const char *filename);
void displayBookDetails(eBook book);
eBook createBook(const char *title, const char *author, int pages);
void turnPage(eBook *book);

// Main function
int main() {
    eBook myBook;
    strcpy(myBook.title, "Mystery of the Missing Piece");
    strcpy(myBook.author, "Jane Doe");
    myBook.pages = 100;
    myBook.currentPage = 0;

    int choice;
    char filename[50] = "mystery.txt"; // Sample filename
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayBookDetails(myBook);
                break;
            case 2:
                readBookContent(filename);
                break;
            case 3:
                turnPage(&myBook);
                break;
            case 4:
                printf("Exiting the reader. Happy reading!\n");
                exit(0);
            default:
                printf("Invalid choice, please try again!\n");
        }
    }
    return 0;
}

void displayMenu() {
    printf("\n=== eBook Reader Menu ===\n");
    printf("1. Show Book Details\n");
    printf("2. Read Book Content\n");
    printf("3. Turn Page\n");
    printf("4. Exit\n");
}

void readBookContent(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }
    char line[256];
    printf("\nReading content from %s:\n", filename);
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
    fclose(file);
}

void displayBookDetails(eBook book) {
    printf("\n=== Book Details ===\n");
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Pages: %d\n", book.pages);
    printf("Current Page: %d\n", book.currentPage + 1); // +1 for user-friendly display
}

void turnPage(eBook *book) {
    if (book->currentPage < book->pages - 1) {
        book->currentPage++;
        printf("Turned to page %d.\n", book->currentPage + 1);
    } else {
        printf("You have reached the end of the book!\n");
    }
}

eBook createBook(const char *title, const char *author, int pages) {
    eBook newBook;
    strcpy(newBook.title, title);
    strcpy(newBook.author, author);
    newBook.pages = pages;
    newBook.currentPage = 0;
    return newBook;
}