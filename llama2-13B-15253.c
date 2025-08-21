//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_SIZE 10

typedef struct {
    char name[50];
    char phone_number[PHONE_NUMBER_SIZE];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int num_entries = 0;

void add_entry(char *name, char *phone_number) {
    if (num_entries == PHONE_BOOK_SIZE) {
        printf("Phone book is full. Please delete some entries before adding new ones.\n");
        return;
    }

    strcpy(phone_book_array[num_entries].name, name);
    strcpy(phone_book_array[num_entries].phone_number, phone_number);
    num_entries++;
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid index. Please try again.\n");
        return;
    }

    memset(&phone_book_array[index], 0, sizeof(phone_book));
    num_entries--;
}

void search_entry(char *name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            printf("Found: %s %s\n", phone_book_array[i].name, phone_book_array[i].phone_number);
            return;
        }
    }

    printf("Not found.\n");
}

int main() {
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    search_entry("John Doe");

    delete_entry(0);

    search_entry("Jane Doe");

    return 0;
}