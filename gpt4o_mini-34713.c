//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 1024
#define MAX_BOOKS 10
#define MAX_TITLE_LENGTH 50

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char *content; // dynamically allocated for each book
    int pageCount;
} Book;

void loadBook(Book *book, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    strcpy(book->title, filename);
    book->content = malloc(PAGE_SIZE * 100); // Allocate memory for content
    int index = 0;

    while (fgets(book->content + index, PAGE_SIZE, file)) {
        index += strlen(book->content + index);
    }
    fclose(file);

    book->pageCount = (index / PAGE_SIZE) + 1; // Calculate number of pages
}

void displayPage(const Book *book, int pageNumber) {
    if (pageNumber < 0 || pageNumber >= book->pageCount) {
        printf("Invalid page number!\n");
        return;
    }

    int start = pageNumber * PAGE_SIZE;
    printf("Page %d of %s:\n", pageNumber + 1, book->title);
    printf("%.*s", PAGE_SIZE, book->content + start);
}

void freeBook(Book *book) {
    free(book->content); // Free allocated memory for content
}

int main() {
    Book books[MAX_BOOKS];
    int bookCount = 0;

    // Load books (you can add paths to your text files here)
    loadBook(&books[bookCount++], "book1.txt");
    loadBook(&books[bookCount++], "book2.txt");

    int currentBook = 0;
    int currentPage = 0;
    char command;

    while (1) {
        displayPage(&books[currentBook], currentPage);
        printf("Enter command (n: next page, p: previous page, b: choose book, q: quit): ");
        command = getchar(); // Get user input
        while (getchar() != '\n'); // Clear input buffer

        switch (command) {
            case 'n':
                if (currentPage < books[currentBook].pageCount - 1) {
                    currentPage++;
                } else {
                    printf("You are on the last page of this book.\n");
                }
                break;
            case 'p':
                if (currentPage > 0) {
                    currentPage--;
                } else {
                    printf("You are on the first page of this book.\n");
                }
                break;
            case 'b':
                printf("Choose a book (0-%d): ", bookCount - 1);
                scanf("%d", &currentBook);
                while (getchar() != '\n'); // Clear input buffer

                if (currentBook < 0 || currentBook >= bookCount) {
                    printf("Invalid book number! Staying on the current book.\n");
                    currentBook = currentBook; // Remain the same book
                } else {
                    currentPage = 0; // Reset page to zero for new book
                }
                break;
            case 'q':
                freeBook(&books[currentBook]);
                printf("Exiting the eBook reader. Goodbye!\n");
                exit(EXIT_SUCCESS);
            default:
                printf("Invalid command! Please try again.\n");
                break;
        }
    }

    // Free all allocated books before exit (Just in case)
    for (int i = 0; i < bookCount; i++) {
        freeBook(&books[i]);
    }

    return 0;
}