//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: detailed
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

Book *read_book(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    Book *book = malloc(sizeof(Book));
    if (book == NULL) {
        fclose(fp);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    int num_lines = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        num_lines++;
    }

    book->num_lines = num_lines;
    book->text = malloc(sizeof(char) * num_lines * MAX_LINE_LENGTH);
    if (book->text == NULL) {
        free(book);
        fclose(fp);
        return NULL;
    }

    rewind(fp);
    int i = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        strcpy(book->text + i * MAX_LINE_LENGTH, line);
        i++;
    }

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

void free_book(Book *book) {
    free(book->title);
    free(book->author);
    free(book->text);
    free(book);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Book *book = read_book(argv[1]);
    if (book == NULL) {
        printf("Error: Could not read book from file %s\n", argv[1]);
        return 1;
    }

    print_book(book);
    free_book(book);

    return 0;
}