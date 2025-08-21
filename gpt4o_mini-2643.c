//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_BOOKS 10

typedef struct Book {
    char title[100];
    char author[100];
    char content[MAX_BUFFER_SIZE * 10];  // Assuming each book can be 10 pages
    int pages;
} Book;

void loadBook(Book *book, const char *filepath) {
    FILE *file = fopen(filepath, "r");
    if (file == NULL) {
        printf("Could not open file %s\n", filepath);
        exit(EXIT_FAILURE);
    }

    strcpy(book->title, filepath); // Set title to file name for simplicity
    strcpy(book->author, "Unknown"); // Setting a default author
    book->pages = 0;

    char buffer[MAX_BUFFER_SIZE];
    while (fgets(buffer, sizeof(buffer), file)) {
        strcat(book->content, buffer);
        if (strchr(buffer, '\n')) {
            book->pages++;
        }
    }
    fclose(file);
}

void displayContent(const char *content, int pageNum) {
    int lineNum = 0;
    const char *lineStart = content;
    const char *lineEnd;

    printf("\n--- Page %d ---\n", pageNum + 1);

    while (lineNum < pageNum && *lineStart) {
        lineEnd = strchr(lineStart, '\n');
        if (lineEnd) {
            lineStart = lineEnd + 1;
            lineNum++;
        } else {
            break; // End of content
        }
    }

    int linesToDisplay = 20; // Display 20 lines per page
    while (linesToDisplay > 0 && *lineStart) {
        lineEnd = strchr(lineStart, '\n');
        if (lineEnd) {
            printf("%.*s\n", (int)(lineEnd - lineStart), lineStart);
            lineStart = lineEnd + 1;
            linesToDisplay--;
        } else {
            printf("%s", lineStart); // Print the last remaining line
            break; // End of content
        }
    }
    printf("\nPress Enter to continue...\n");
    getchar(); // Wait for user input
}

void readBook(Book *book) {
    int currentPage = 0;
    while (currentPage < book->pages) {
        displayContent(book->content, currentPage);
        currentPage++;
    }
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;
    
    // Load books from files
    loadBook(&books[numBooks++], "book1.txt");
    loadBook(&books[numBooks++], "book2.txt");

    int choice;
    do {
        printf("\nEbook Reader Menu:\n");
        for (int i = 0; i < numBooks; i++) {
            printf("%d. %s by %s\n", i + 1, books[i].title, books[i].author);
        }
        printf("0. Exit\n");
        printf("Select a book to read (1-%d): ", numBooks);
        scanf("%d", &choice);
        getchar(); // Clear the newline character from input buffer

        if (choice > 0 && choice <= numBooks) {
            readBook(&books[choice - 1]);
        }
    } while (choice != 0);

    return 0;
}