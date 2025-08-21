//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_BOOKS 10

typedef struct {
    char title[100];
    char author[100];
    char content[MAX_LINE_LENGTH * 100]; // Store up to 100 lines
    int lineCount;
} eBook;

void loadBook(eBook *book, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    // Read book title and author from the first two lines
    fgets(book->title, sizeof(book->title), file);
    fgets(book->author, sizeof(book->author), file);
    
    // Remove newline characters at the end
    book->title[strcspn(book->title, "\n")] = 0; 
    book->author[strcspn(book->author, "\n")] = 0;

    // Read the rest of the book content
    book->lineCount = 0;
    while (fgets(book->content + book->lineCount * MAX_LINE_LENGTH, MAX_LINE_LENGTH, file) && book->lineCount < 100) {
        book->lineCount++;
    }
    
    fclose(file);
}

void displayBook(eBook *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n");
    for (int i = 0; i < book->lineCount; i++) {
        printf("%s", book->content + i * MAX_LINE_LENGTH);
    }
}

void searchWord(eBook *book, const char *word) {
    int found = 0;
    printf("Searching for \"%s\"...\n", word);
    for (int i = 0; i < book->lineCount; i++) {
        if (strstr(book->content + i * MAX_LINE_LENGTH, word) != NULL) {
            printf("Found on line %d: %s", i + 1, book->content + i * MAX_LINE_LENGTH);
            found = 1;
        }
    }
    if (!found) {
        printf("Word \"%s\" not found in the book.\n", word);
    }
}

int main() {
    eBook books[MAX_BOOKS];
    int bookCount = 0;

    while (bookCount < MAX_BOOKS) {
        char filename[100];
        printf("Enter the name of the eBook file (or type 'exit' to quit): ");
        fgets(filename, sizeof(filename), stdin);
        filename[strcspn(filename, "\n")] = 0; // Remove newline character
        
        if (strcmp(filename, "exit") == 0) {
            break;
        }

        loadBook(&books[bookCount], filename);
        bookCount++;

        char choice;
        do {
            printf("\nOptions:\n");
            printf("1. Display Book\n");
            printf("2. Search Word\n");
            printf("3. Load Another Book\n");
            printf("4. Exit\n");
            printf("Choose an option: ");
            choice = getchar();
            getchar(); // Clear the newline character from the buffer

            switch (choice) {
                case '1':
                    displayBook(&books[bookCount - 1]);
                    break;
                case '2': {
                    char searchTerm[100];
                    printf("Enter the word to search: ");
                    fgets(searchTerm, sizeof(searchTerm), stdin);
                    searchTerm[strcspn(searchTerm, "\n")] = 0; // Remove newline character
                    searchWord(&books[bookCount - 1], searchTerm);
                    break;
                }
                case '3':
                    break;
                case '4':
                    return 0;
                default:
                    printf("Invalid option! Please try again.\n");
            }
        } while (choice != '3');
    }
    
    return 0;
}