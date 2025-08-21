//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_CONTACT][11];
    int num_numbers;
} Contact;

void add_contact(Contact* phone_book, int num_contacts, char* name, char* number) {
    if (num_contacts == 0) {
        printf("Phone book is full.\n");
        return;
    }

    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }

    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].numbers[0], number);
    phone_book[num_contacts].num_numbers = 1;
    num_contacts++;
}

void print_contact(Contact contact) {
    printf("Name: %s\n", contact.name);
    int i;
    for (i = 0; i < contact.num_numbers; i++) {
        printf("Number %d: %s\n", i+1, contact.numbers[i]);
    }
}

void search_contact(Contact* phone_book, int num_contacts, char* name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            print_contact(phone_book[i]);
            return;
        }
    }

    printf("Contact not found.\n");
}

int main() {
    Contact phone_book[10];
    int num_contacts = 0;

    add_contact(phone_book, num_contacts, "John Doe", "123-456-7890");
    add_contact(phone_book, num_contacts, "Jane Smith", "987-654-3210");

    search_contact(phone_book, num_contacts, "John Doe");
    search_contact(phone_book, num_contacts, "Jane Smith");

    return 0;
}