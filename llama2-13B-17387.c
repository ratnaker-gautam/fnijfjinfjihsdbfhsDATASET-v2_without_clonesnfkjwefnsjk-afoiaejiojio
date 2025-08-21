//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_SIZE 10

typedef struct {
    char name[50];
    char phone_number[PHONE_NUMBER_SIZE];
} phone_book_entry_t;

phone_book_entry_t phone_book[PHONE_BOOK_SIZE];
int current_size = 0;

void add_entry(char *name, char *phone_number) {
    if (current_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Sorry, cannot add any more entries.\n");
        return;
    }

    strcpy(phone_book[current_size].name, name);
    strcpy(phone_book[current_size].phone_number, phone_number);
    current_size++;
}

void remove_entry(char *name) {
    int i;
    for (i = 0; i < current_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            break;
        }
    }
    if (i < current_size) {
        memset(&phone_book[i], 0, sizeof(phone_book_entry_t));
        current_size--;
    } else {
        printf("Entry not found! Sorry, cannot remove any entries.\n");
    }
}

void search_entry(char *name) {
    int i;
    for (i = 0; i < current_size; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found entry: %s %s\n", phone_book[i].name, phone_book[i].phone_number);
            return;
        }
    }
    printf("Entry not found! Sorry, cannot find any entries.\n");
}

int main() {
    srand(time(NULL));

    // Add some entries
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Remove an entry
    remove_entry("Jane Doe");

    // Search for an entry
    search_entry("John Doe");

    return 0;
}