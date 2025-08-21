//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE 100
#define MAX_LINE 256
#define MAX_BOOKS 10

typedef struct {
    char title[MAX_TITLE];
    FILE *file;
} Book;

void clearScreen() {
    // Clear the screen
    printf("\033[H\033[J");
}

void printBookList(Book books[], int count) {
    printf("\n--- Available Books ---\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, books[i].title);
    }
    printf("------------------------\n");
    printf("Select a book (1-%d) or 0 to exit: ", count);
}

void readBook(Book *book) {
    char line[MAX_LINE];
    // Check if the book file is valid
    if (book->file == NULL) {
        printf("Error opening book file!\n");
        return;
    }
    printf("\n--- Reading: %s ---\n", book->title);
    while (fgets(line, sizeof(line), book->file) != NULL) {
        printf("%s", line);
    }
    // Reset file pointer for future reads
    rewind(book->file);
}

int main() {
    Book books[MAX_BOOKS];
    int bookCount = 0;
    char input[10];
    
    // File loading section
    FILE *bookList = fopen("book_list.txt", "r");
    if (bookList == NULL) {
        fprintf(stderr, "Could not open book list.\n");
        exit(EXIT_FAILURE);
    }

    // Load available books
    while (fgets(books[bookCount].title, MAX_TITLE, bookList) != NULL && bookCount < MAX_BOOKS) {
        // Remove newline character from title
        books[bookCount].title[strcspn(books[bookCount].title, "\n")] = 0;
        books[bookCount].file = fopen(books[bookCount].title, "r");
        bookCount++;
    }
    fclose(bookList);
    
    // Main loop
    while (1) {
        clearScreen(); // Clear screen
        printBookList(books, bookCount); // Print book list

        // Get user input
        printf("Enter choice: ");
        fgets(input, sizeof(input), stdin);
        
        int choice = atoi(input);
        
        if (choice == 0) { // Exit condition
            break;
        } else if (choice > 0 && choice <= bookCount) {
            readBook(&books[choice - 1]); // Read chosen book
        } else {
            printf("Invalid choice, please select again.\n");
            continue;
        }
    }
    
    // Closing files
    for (int i = 0; i < bookCount; i++) {
        fclose(books[i].file);
    }
    
    printf("Goodbye!\n");
    return 0;
}