//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_BOOK_TITLE_LENGTH 32
#define MAX_BOOK_AUTHOR_LENGTH 32
#define MAX_BOOK_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_BOOK_TITLE_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    char content[MAX_BOOK_CONTENT_LENGTH];
} Book;

void readBook(Book* book) {
    char line[MAX_LINE_LENGTH];
    FILE* file = fopen("book.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open book file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "Title: ", 7) == 0) {
            strncpy(book->title, line + 7, MAX_BOOK_TITLE_LENGTH - 1);
            book->title[MAX_BOOK_TITLE_LENGTH - 1] = '\0';
        } else if (strncmp(line, "Author: ", 8) == 0) {
            strncpy(book->author, line + 8, MAX_BOOK_AUTHOR_LENGTH - 1);
            book->author[MAX_BOOK_AUTHOR_LENGTH - 1] = '\0';
        } else {
            strncat(book->content, line, MAX_BOOK_CONTENT_LENGTH - strlen(book->content) - 1);
        }
    }

    fclose(file);
}

void printBook(Book* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n", book->content);
}

int main() {
    Book book;
    readBook(&book);
    printBook(&book);

    return 0;
}