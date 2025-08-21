//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>

struct PhoneBookEntry {
    char name[100];
    char number[20];
};

void add_entry(struct PhoneBookEntry *book, const char *name, const char *number) {
    if (name!= NULL && number!= NULL) {
        book->name[0] = '\0';
        strcpy(book->name, name);
        book->number[0] = '\0';
        strcpy(book->number, number);
    }
}

void delete_entry(struct PhoneBookEntry *book, const char *name) {
    if (name!= NULL) {
        for (int i = 0; i < 100; i++) {
            if (strcmp(book->name, name) == 0) {
                for (int j = 0; j < 20; j++) {
                    book->number[j] = '\0';
                }
            }
        }
    }
}

void print_book(struct PhoneBookEntry *book) {
    for (int i = 0; i < 100; i++) {
        printf("%s: %s\n", book->name, book->number);
    }
}

int main() {
    struct PhoneBookEntry phoneBook[100];
    for (int i = 0; i < 100; i++) {
        phoneBook[i].name[0] = '\0';
        phoneBook[i].number[0] = '\0';
    }

    add_entry(phoneBook, "John Doe", "1234567890");
    add_entry(phoneBook, "Jane Smith", "0987654321");

    print_book(phoneBook);

    delete_entry(phoneBook, "John Doe");
    delete_entry(phoneBook, "Jane Smith");

    print_book(phoneBook);

    return 0;
}