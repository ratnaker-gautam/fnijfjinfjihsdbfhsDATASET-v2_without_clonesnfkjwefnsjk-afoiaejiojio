//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 1024
#define MAX_PAGE_SIZE 64

typedef struct book {
    char title[50];
    char author[50];
    int pages;
    char *content;
} book;

book current_book;
int current_page = 0;

void init_book(book *b, char *title, char *author) {
    strcpy(b->title, title);
    strcpy(b->author, author);
    b->pages = 0;
    b->content = NULL;
}

void add_page(book *b, char *content) {
    b->pages++;
    if (b->content == NULL) {
        b->content = malloc(MAX_PAGE_SIZE);
    } else {
        char *new_content = realloc(b->content, b->pages * MAX_PAGE_SIZE);
        if (new_content == NULL) {
            printf("Error: unable to allocate memory for page %d\n", b->pages);
            return;
        }
        b->content = new_content;
    }
    strcat(b->content, content);
}

void display_book(book *b) {
    printf("Title: %s\nAuthor: %s\nPages: %d\n", b->title, b->author, b->pages);
    for (int i = 0; i < b->pages; i++) {
        printf("%d: %s\n", i, b->content + (i * MAX_PAGE_SIZE));
    }
}

void turn_page(book *b) {
    if (current_page < b->pages - 1) {
        current_page++;
        add_page(b, "Turning page...");
    }
}

int main() {
    book b;
    init_book(&b, "The Great Gatsby", "F. Scott Fitzgerald");
    display_book(&b);

    while (1) {
        turn_page(&b);
    }

    return 0;
}