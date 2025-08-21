//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define NAME_MAX_LENGTH 20
#define PHONE_MAX_LENGTH 10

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
        if (strcmp(book->names[i], name) == 0) {
            break;
        }
    }

    if (i == PHONE_BOOK_SIZE) {
        printf("Error: Contact already exists in the phone book.\n");
        return;
    }

    strcpy(book->names[i], name);
    strcpy(book->phones[i], phone);
}

void print_contacts(struct phone_book *book) {
    int i;

    for (i = 0; i < PHONE_BOOK_SIZE; i++) {
        printf("%s: %s\n", book->names[i], book->phones[i]);
    }
}

int main() {
    struct phone_book book;

    init_phone_book(&book);

    add_contact(&book, "John Doe", "555-1234");
    add_contact(&book, "Jane Doe", "555-5678");
    add_contact(&book, "Bob Smith", "555-9012");

    print_contacts(&book);

    return 0;
}