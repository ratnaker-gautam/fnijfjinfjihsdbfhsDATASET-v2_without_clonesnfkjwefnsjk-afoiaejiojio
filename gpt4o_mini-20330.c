//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PAGE_SIZE 1024    // Maximum characters per page
#define MAX_BOOK_LENGTH 10000 // Max length of book to limit memory usage.

typedef struct {
    char title[256];
    char author[256];
    char content[MAX_BOOK_LENGTH];
} Book;

void loadBook(const char *filename, Book *book) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file!");
        exit(EXIT_FAILURE);
    }

    fgets(book->title, sizeof(book->title), file);
    fgets(book->author, sizeof(book->author), file);
    
    // Read the content of the book
    size_t bytesRead = fread(book->content, sizeof(char), MAX_BOOK_LENGTH, file);
    book->content[bytesRead] = '\0';

    fclose(file);
}

void displayPage(const Book *book, int pageNumber) {
    int start = pageNumber * PAGE_SIZE;
    if (start >= strlen(book->content)) {
        printf("End of book reached.\n");
        return;
    }

    printf("Title: %s", book->title);
    printf("Author: %s", book->author);
    printf("\n--- Page %d ---\n", pageNumber + 1);
    
    for (int i = start; i < start + PAGE_SIZE && i < strlen(book->content); i++) {
        putchar(book->content[i]);
    }
    
    printf("\n\nPress 'n' for next page, 'p' for previous page, or 'q' to quit.\n");
}

void ebookReader(const char *filename) {
    Book book = {0};
    loadBook(filename, &book);

    int pageNumber = 0;
    char command;

    while (1) {
        displayPage(&book, pageNumber);
        command = getchar();
        getchar(); // Consume the newline character

        if (command == 'n') {
            pageNumber++;
        } else if (command == 'p') {
            if (pageNumber > 0) {
                pageNumber--;
            } else {
                printf("You are already on the first page.\n");
            }
        } else if (command == 'q') {
            break;
        } else {
            printf("Invalid command! Please enter 'n', 'p', or 'q'.\n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ebook_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    ebookReader(argv[1]);
    return EXIT_SUCCESS;
}