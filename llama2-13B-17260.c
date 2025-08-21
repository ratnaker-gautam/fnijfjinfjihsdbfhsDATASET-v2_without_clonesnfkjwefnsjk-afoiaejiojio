//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define BUFFER_SIZE 4096

typedef struct {
    char *name;
    char *author;
    char *publisher;
    int pages;
    int price;
} Book;

typedef struct {
    Book book;
    int page;
} Context;

Context current_context = {
    .book = {
        .name = "The Great Gatsby",
        .author = "F. Scott Fitzgerald",
        .publisher = "Charles Scribner's Sons",
        .pages = 224,
        .price = 19.99,
    },
    .page = 0,
};

void load_book(const char *file_name) {
    FILE *file = fopen(file_name, "r");
    char buffer[BUFFER_SIZE];
    int count = fread(buffer, 1, BUFFER_SIZE, file);
    buffer[count] = '\0';
    current_context.book.name = buffer;
    current_context.book.author = buffer;
    current_context.book.publisher = buffer;
    current_context.book.pages = strtol(buffer, NULL, 10);
    current_context.book.price = strtol(buffer, NULL, 10);
}

void next_page() {
    if (current_context.page < current_context.book.pages) {
        current_context.page++;
        printf("Page %d of %d\n", current_context.page, current_context.book.pages);
    }
}

void prev_page() {
    if (current_context.page > 0) {
        current_context.page--;
        printf("Page %d of %d\n", current_context.page, current_context.book.pages);
    }
}

int main() {
    load_book("gatsby.txt");
    while (1) {
        next_page();
        printf("Current page: %d\n", current_context.page);
        printf("Current book: %s\n", current_context.book.name);
        printf("Current author: %s\n", current_context.book.author);
        printf("Current publisher: %s\n", current_context.book.publisher);
        printf("Current price: $%d\n", current_context.book.price);
    }
    return 0;
}