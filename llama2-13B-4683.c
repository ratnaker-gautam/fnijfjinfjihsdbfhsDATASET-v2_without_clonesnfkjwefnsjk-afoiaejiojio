//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define NAME_MAX_LENGTH 50
#define PHONE_MAX_LENGTH 20

struct phone_book {
    char names[PHONE_BOOK_SIZE][NAME_MAX_LENGTH];
    char phones[PHONE_BOOK_SIZE][PHONE_MAX_LENGTH];
};

void init_phone_book(struct phone_book *book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        book->names[i][0] = '\0';
        book->phones[i][0] = '\0';
    }
}

void add_contact(struct phone_book *book, char *name, char *phone) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        if (strlen(book->names[i]) == 0) {
            strcpy(book->names[i], name);
            strcpy(book->phones[i], phone);
            break;
        }
    }
}

void print_contacts(struct phone_book *book) {
    int i;
    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s %s\n", book->names[i], book->phones[i]);
    }
}

int main() {
    struct phone_book book;
    init_phone_book(&book);

    add_contact(&book, "Alice", "555-1234");
    add_contact(&book, "Bob", "555-2345");
    add_contact(&book, "Charlie", "555-3456");

    print_contacts(&book);

    return 0;
}