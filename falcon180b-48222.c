//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS 5

struct phone_number {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBERS][20];
    int num_entries;
};

struct phone_number *create_phone_book(void) {
    struct phone_number *phone_book = (struct phone_number *) malloc(sizeof(struct phone_number));
    if (phone_book == NULL) {
        printf("Error: failed to create phone book.\n");
        exit(1);
    }
    phone_book->num_entries = 0;
    return phone_book;
}

void add_entry(struct phone_number *phone_book, char *name, char *number) {
    if (phone_book->num_entries >= MAX_NUMBERS) {
        printf("Error: phone book is full.\n");
        return;
    }
    strcpy(phone_book->name, name);
    strcpy(phone_book->number[phone_book->num_entries], number);
    phone_book->num_entries++;
}

void display_entries(struct phone_number *phone_book) {
    int i;
    for (i = 0; i < phone_book->num_entries; i++) {
        printf("%s - %s\n", phone_book->name, phone_book->number[i]);
    }
}

void search_entry(struct phone_number *phone_book, char *name) {
    int i;
    for (i = 0; i < phone_book->num_entries; i++) {
        if (strcmp(phone_book->name, name) == 0) {
            printf("%s - %s\n", phone_book->name, phone_book->number[i]);
            return;
        }
    }
    printf("Entry not found.\n");
}

int main() {
    struct phone_number *phone_book = create_phone_book();
    add_entry(phone_book, "John Doe", "555-1234");
    add_entry(phone_book, "Jane Smith", "555-5678");
    display_entries(phone_book);
    search_entry(phone_book, "John Doe");
    search_entry(phone_book, "Bob");
    free(phone_book);
    return 0;
}