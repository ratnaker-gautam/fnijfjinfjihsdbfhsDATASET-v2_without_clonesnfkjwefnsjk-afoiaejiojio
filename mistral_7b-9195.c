//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct book {
    char title[50];
    char author[50];
    int quantity;
} Book;

typedef struct inventory {
    Book books[MAX_BOOKS];
    int count;
} Inventory;

void error(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

void add_book(Inventory *inv, const char *title, const char *author, int qty) {
    if (inv->count >= MAX_BOOKS) {
        error("Inventory is full.");
    }
    strcpy(inv->books[inv->count].title, title);
    strcpy(inv->books[inv->count].author, author);
    inv->books[inv->count].quantity = qty;
    inv->count++;
}

void display_inventory(const Inventory *inv) {
    printf("Current inventory:\n");
    for (int i = 0; i < inv->count; i++) {
        printf("%s by %s: %d\n", inv->books[i].title, inv->books[i].author, inv->books[i].quantity);
    }
}

int main() {
    Inventory library;
    library.count = 0;

    add_book(&library, "The Art of Computer Programming", "Donald E. Knuth", 3);
    add_book(&library, "Tao Te Ching", "Lao Tzu", 5);
    add_book(&library, "A Brief History of Time", "Stephen Hawking", 7);

    display_inventory(&library);

    return 0;
}