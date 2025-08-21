//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 80
#define MAX_BOOK_TITLE_LENGTH 50
#define MAX_BOOK_AUTHOR_LENGTH 50
#define MAX_BOOK_CHAPTER_TITLE_LENGTH 50
#define MAX_BOOK_CHAPTER_CONTENT_LENGTH 500

typedef struct {
    char title[MAX_BOOK_TITLE_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    int num_chapters;
    struct {
        char title[MAX_BOOK_CHAPTER_TITLE_LENGTH];
        char content[MAX_BOOK_CHAPTER_CONTENT_LENGTH];
    } chapters[10];
} Book;

void read_book(FILE *fp, Book *book) {
    char line[MAX_LINE_LENGTH];
    int i = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        if (i == 0) {
            strcpy(book->title, line);
        } else if (i == 1) {
            strcpy(book->author, line);
        } else {
            char *chapter_title = strtok(line, ":");
            char *chapter_content = strtok(NULL, ":");

            strcpy(book->chapters[i].title, chapter_title);
            strcpy(book->chapters[i].content, chapter_content);

            i++;
        }
    }

    book->num_chapters = i;
}

void print_book(const Book *book) {
    printf("Book Title: %s\n", book->title);
    printf("Book Author: %s\n", book->author);
    printf("Number of Chapters: %d\n", book->num_chapters);

    for (int i = 0; i < book->num_chapters; i++) {
        printf("Chapter %d Title: %s\n", i + 1, book->chapters[i].title);
        printf("Chapter %d Content:\n%s\n", i + 1, book->chapters[i].content);
    }
}

int main() {
    FILE *fp;
    fp = fopen("book.txt", "r");

    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    Book book;
    read_book(fp, &book);
    fclose(fp);

    print_book(&book);

    return 0;
}