//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_BOOK_SIZE 1000000

typedef struct {
    char title[MAX_LINE_SIZE];
    char author[MAX_LINE_SIZE];
    char content[MAX_BOOK_SIZE];
} Book;

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    Book book;

    fp = fopen("example.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    // read book title
    fgets(line, MAX_LINE_SIZE, fp);
    strcpy(book.title, line);

    // read book author
    fgets(line, MAX_LINE_SIZE, fp);
    strcpy(book.author, line);

    // read book content
    char *content_ptr = book.content;
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        strncat(content_ptr, line, MAX_BOOK_SIZE - strlen(content_ptr));
        content_ptr += strlen(line);
    }

    // close file
    fclose(fp);

    // print book info
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);

    // print book content
    printf("Book Content:\n");
    printf("%s", book.content);

    return 0;
}