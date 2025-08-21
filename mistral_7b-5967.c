//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PAGE_SIZE 1024
#define MAX_NUM_PAGES 1000

typedef struct Book {
    char title[100];
    char author[100];
    char content[MAX_NUM_PAGES][MAX_PAGE_SIZE];
    int num_pages;
} Book;

void read_file(FILE *fp, Book *book) {
    char line[MAX_PAGE_SIZE];
    int page_num = 0;

    fgets(book->title, sizeof(book->title), fp);
    fgets(book->author, sizeof(book->author), fp);

    while (fgets(line, sizeof(line), fp) && page_num < MAX_NUM_PAGES) {
        strcpy(book->content[page_num], line);
        page_num++;
    }

    book->num_pages = page_num;
}

void print_page(int page_num, Book *book) {
    if (page_num >= 0 && page_num < book->num_pages)
        printf("%s", book->content[page_num]);
    else
        printf("Invalid page number.\n");
}

void print_book(Book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);

    for (int i = 0; i < book.num_pages; i++) {
        printf("\nPage %d:\n", i + 1);
        print_page(i, &book);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ebook.txt>\n", argv[0]);
        return 1;
    }

    Book book;
    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    read_file(fp, &book);
    print_book(book);

    fclose(fp);
    return 0;
}