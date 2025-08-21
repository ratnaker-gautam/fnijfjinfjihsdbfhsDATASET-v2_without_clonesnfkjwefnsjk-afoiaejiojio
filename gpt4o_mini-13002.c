//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 256
#define MAX_CONTENT_LENGTH 2048

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

void initializeBooks(Book *books) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        strcpy(books[i].title, ""); 
        strcpy(books[i].content, "");
    }
}

int loadBooks(const char *filePath, Book *books) {
    FILE *file = fopen(filePath, "r");
    if (!file) {
        printf("Could not open book file.\n");
        return -1;
    }

    int count = 0;
    while (count < MAX_BOOKS && fgets(books[count].title, MAX_TITLE_LENGTH, file) != NULL) {
        books[count].title[strcspn(books[count].title, "\n")] = 0; // Remove newline

        if (fgets(books[count].content, MAX_CONTENT_LENGTH, file) != NULL) {
            books[count].content[strcspn(books[count].content, "\n")] = 0; // Remove newline
            count++;
        }
    }

    fclose(file);
    return count;
}

void displayBooks(Book *books, int count) {
    printf("\nAvailable Books:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, books[i].title);
    }
}

void readBook(Book *book) {
    printf("\nReading: %s\n", book->title);
    printf("Content:\n%s\n", book->content);
}

void saveBookmark(int bookmarkIndex) {
    FILE *bookmarkFile = fopen("bookmark.txt", "w");
    if (bookmarkFile) {
        fprintf(bookmarkFile, "%d\n", bookmarkIndex);
        fclose(bookmarkFile);
    } else {
        printf("Could not save bookmark.\n");
    }
}

int loadBookmark() {
    int bookmarkIndex = -1;
    FILE *bookmarkFile = fopen("bookmark.txt", "r");
    if (bookmarkFile) {
        fscanf(bookmarkFile, "%d", &bookmarkIndex);
        fclose(bookmarkFile);
    }
    return bookmarkIndex;
}

int main() {
    Book books[MAX_BOOKS];
    initializeBooks(books);
    
    const char *filePath = "books.txt"; // Create a file books.txt containing books data before running
    int bookCount = loadBooks(filePath, books);
    if (bookCount < 0) {
        return 1;
    }

    int bookmarkIndex = loadBookmark();
    if (bookmarkIndex >= 0 && bookmarkIndex < bookCount) {
        printf("Loading last read book from bookmark...\n");
        readBook(&books[bookmarkIndex]);
    } else {
        displayBooks(books, bookCount);
        
        int choice = 0;
        do {
            printf("\nEnter the number of the book to read (0 to exit): ");
            scanf("%d", &choice);
            if (choice > 0 && choice <= bookCount) {
                readBook(&books[choice - 1]);
                saveBookmark(choice - 1);
            }
        } while (choice != 0);
    }

    printf("Thank you for using the ebook reader.\n");
    return 0;
}