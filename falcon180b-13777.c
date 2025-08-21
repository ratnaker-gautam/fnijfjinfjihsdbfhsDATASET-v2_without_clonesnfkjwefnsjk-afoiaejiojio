//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE (1000000)
#define MAX_LINE_LENGTH (1024)
#define MAX_NUM_BOOKS (10)

typedef struct {
    char title[MAX_LINE_LENGTH];
    char author[MAX_LINE_LENGTH];
    char content[MAX_BOOK_SIZE];
    int num_pages;
} Book;

void load_book(Book *book, FILE *fp) {
    fscanf(fp, "%s\n%s\n%d\n", book->title, book->author, &book->num_pages);
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)) {
        strcat(book->content, line);
    }
}

int main() {
    FILE *fp;
    char filename[MAX_LINE_LENGTH];
    Book books[MAX_NUM_BOOKS];
    int num_books = 0;

    printf("Enter filename: ");
    scanf("%s", filename);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    while (fgets(filename, MAX_LINE_LENGTH, fp)) {
        if (num_books >= MAX_NUM_BOOKS) {
            printf("Error: Too many books.\n");
            exit(1);
        }
        load_book(&books[num_books], fp);
        num_books++;
    }

    fclose(fp);

    printf("List of books:\n");
    for (int i = 0; i < num_books; i++) {
        printf("%s by %s (%d pages)\n", books[i].title, books[i].author, books[i].num_pages);
    }

    return 0;
}