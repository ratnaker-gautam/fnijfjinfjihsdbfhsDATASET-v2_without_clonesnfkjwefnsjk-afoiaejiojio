//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_LENGTH 100000
#define MAX_LINE_LENGTH 256

typedef struct {
    char title[MAX_LINE_LENGTH];
    char author[MAX_LINE_LENGTH];
    char content[MAX_BOOK_LENGTH];
} Book;

void loadBook(FILE *file, Book *book) {
    char line[MAX_LINE_LENGTH];
    char *title = NULL, *author = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "Title:", 6) == 0) {
            title = strchr(line, ':') + 1;
        } else if (strncmp(line, "Author:", 7) == 0) {
            author = strchr(line, ':') + 1;
        } else if (title!= NULL && author!= NULL) {
            if (strlen(book->content) + strlen(line) + 1 > MAX_BOOK_LENGTH) {
                printf("Error: book content too long\n");
                exit(1);
            }
            strcat(book->content, line);
        }
    }

    if (title == NULL || author == NULL) {
        printf("Error: missing title or author\n");
        exit(1);
    }

    strcpy(book->title, title);
    strcpy(book->author, author);
}

void displayBook(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s", book->content);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <ebook_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        return 1;
    }

    Book book;
    loadBook(file, &book);
    fclose(file);

    displayBook(&book);

    return 0;
}