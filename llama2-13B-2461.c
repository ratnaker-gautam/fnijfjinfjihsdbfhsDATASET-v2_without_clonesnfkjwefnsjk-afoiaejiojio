//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define NAME_MAX_LENGTH 256
#define PHONE_MAX_LENGTH 20

typedef struct {
    char name[NAME_MAX_LENGTH];
    char phone[PHONE_MAX_LENGTH];
} phone_entry_t;

phone_entry_t phone_book[PHONE_BOOK_SIZE];
int curr_size = 0;

void add_entry(char *name, char *phone);
void display_entries();

int main() {
    char name[NAME_MAX_LENGTH];
    char phone[PHONE_MAX_LENGTH];

    // Add some entries
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Display the entries
    display_entries();

    return 0;
}

void add_entry(char *name, char *phone) {
    // Check if the phone book is full
    if (curr_size == PHONE_BOOK_SIZE) {
        printf("Phone book is full! No more entries can be added.\n");
        return;
    }

    // Copy the name and phone number into the phone book
    strcpy(phone_book[curr_size].name, name);
    strcpy(phone_book[curr_size].phone, phone);

    // Increment the size of the phone book
    curr_size++;
}

void display_entries() {
    int i;

    printf("Phone Book:\n");

    for (i = 0; i < curr_size; i++) {
        printf("%d: %s %s\n", i, phone_book[i].name, phone_book[i].phone);
    }

    printf("\n");
}