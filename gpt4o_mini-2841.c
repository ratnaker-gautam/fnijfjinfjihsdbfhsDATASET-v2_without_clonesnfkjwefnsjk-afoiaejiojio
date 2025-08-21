//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

void init_books(Book *books, int *count) {
    *count = 0;
    FILE *file = fopen("books.txt", "r");
    if (file == NULL) {
        printf("In the quiet of the wasteland, a flickering terminal appears.\n");
        printf("No books found. The knowledge of the past has crumbled.\n");
        return;
    }

    while (*count < MAX_BOOKS && fscanf(file, "%99[^\n]\n%999[^\n]\n", books[*count].title, books[*count].content) == 2) {
        (*count)++;
    }
    fclose(file);
    printf("Books discovered in the remnants of civilization:\n");
    for (int i = 0; i < *count; i++) {
        printf("%d: %s\n", i + 1, books[i].title);
    }
}

void read_book(Book *book) {
    printf("\nOpening the pages of: %s\n", book->title);
    printf("Content:\n%s\n", book->content);
    printf("The wisdom of old times echoes in the emptiness...\n");
}

void destroy_knowledge(Book *books, int count) {
    printf("Destroying the remnants of knowledge...\n");
    for (int i = 0; i < count; i++) {
        memset(books[i].title, 0, MAX_TITLE_LENGTH);
        memset(books[i].content, 0, MAX_CONTENT_LENGTH);
    }
    printf("All traces of knowledge obliterated.\n");
}

int main() {
    Book books[MAX_BOOKS];
    int count = 0;

    init_books(books, &count);

    if (count == 0) {
        return 0; // No books to read
    }

    printf("Enter the number of the book you wish to read or 0 to exit:\n");

    int choice;
    while (1) {
        printf("Choice (1-%d or 0 to quit): ", count);
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Leaving the haunting silence behind...\n");
            break;
        } else if (choice < 1 || choice > count) {
            printf("What was that? Make your choice wisely...\n");
        } else {
            read_book(&books[choice - 1]);
        }
    }

    destroy_knowledge(books, count);
    return 0;
}