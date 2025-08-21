//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *title;
    char *author;
    char *text;
    int num_lines;
} Book;

Book *read_book(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        return NULL;
    }

    Book *book = malloc(sizeof(Book));
    if (book == NULL) {
        perror("Error allocating memory for book");
        fclose(fp);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    int num_lines = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        num_lines++;
    }
    rewind(fp);

    book->title = malloc(strlen(line) + 1);
    if (book->title == NULL) {
        perror("Error allocating memory for title");
        fclose(fp);
        free(book);
        return NULL;
    }
    strcpy(book->title, line);

    book->author = malloc(strlen(line) + 1);
    if (book->author == NULL) {
        perror("Error allocating memory for author");
        fclose(fp);
        free(book->title);
        free(book);
        return NULL;
    }
    strcpy(book->author, line);

    book->text = malloc(num_lines * MAX_LINE_LENGTH);
    if (book->text == NULL) {
        perror("Error allocating memory for text");
        fclose(fp);
        free(book->title);
        free(book->author);
        free(book);
        return NULL;
    }
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        strcpy(book->text + i * MAX_LINE_LENGTH, line);
        i++;
    }
    book->num_lines = num_lines;

    fclose(fp);
    return book;
}

void print_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Text:\n");
    for (int i = 0; i < book->num_lines; i++) {
        printf("%s", book->text + i * MAX_LINE_LENGTH);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Book *book = read_book(argv[1]);
    if (book == NULL) {
        return EXIT_FAILURE;
    }

    print_book(book);

    free(book->title);
    free(book->author);
    free(book->text);
    free(book);

    return EXIT_SUCCESS;
}