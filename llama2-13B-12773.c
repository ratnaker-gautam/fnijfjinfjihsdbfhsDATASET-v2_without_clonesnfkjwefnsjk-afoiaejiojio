//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: shocked
/* SHOCKING PHONE BOOK PROGRAM */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_MAX_SIZE 100
#define PHONE_BOOK_ENTRY_SIZE 50

struct phone_book_entry {
    char name[PHONE_BOOK_ENTRY_SIZE];
    char phone_number[PHONE_BOOK_ENTRY_SIZE];
};

struct phone_book {
    int size;
    struct phone_book_entry entries[PHONE_BOOK_MAX_SIZE];
};

void add_entry(struct phone_book *book, char *name, char *phone_number) {
    if (book->size == PHONE_BOOK_MAX_SIZE) {
        printf("SHOCK! The phone book is full! No more entries can be added.\n");
        return;
    }

    strcpy(book->entries[book->size].name, name);
    strcpy(book->entries[book->size].phone_number, phone_number);
    book->size++;

    printf("ENTRY ADDED: %s %s\n", name, phone_number);
}

void search_entry(struct phone_book *book, char *name) {
    int i;

    for (i = 0; i < book->size; i++) {
        if (strcmp(book->entries[i].name, name) == 0) {
            printf("FOUND: %s %s\n", book->entries[i].name, book->entries[i].phone_number);
            return;
        }
    }

    printf("NOT FOUND: %s\n", name);
}

int main() {
    struct phone_book book;

    book.size = 0;

    add_entry(&book, "John Doe", "555-1234");
    add_entry(&book, "Jane Doe", "555-5678");
    add_entry(&book, "Jim Brown", "555-9012");

    search_entry(&book, "Jane Doe");

    return 0;
}