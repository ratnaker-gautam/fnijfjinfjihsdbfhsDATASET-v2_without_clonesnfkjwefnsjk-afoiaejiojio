//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_CONTACT][16];
    int num_numbers;
} Contact;

void add_contact(Contact *phone_book, int num_contacts, char *name, char *number) {
    strcpy(phone_book[num_contacts].name, name);
    strcpy(phone_book[num_contacts].numbers[phone_book[num_contacts].num_numbers++], number);
}

void print_contact(Contact contact) {
    printf("Name: %s\n", contact.name);
    for (int i = 0; i < contact.num_numbers; i++) {
        printf("Number %d: %s\n", i + 1, contact.numbers[i]);
    }
}

void print_phone_book(Contact *phone_book, int num_contacts) {
    for (int i = 0; i < num_contacts; i++) {
        print_contact(phone_book[i]);
        printf("\n");
    }
}

int main() {
    Contact phone_book[100];
    int num_contacts = 0;

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *name = strtok(input, ",");
        char *number = strtok(NULL, ",");

        if (name == NULL || number == NULL) {
            printf("Invalid input.\n");
            continue;
        }

        add_contact(phone_book, num_contacts, name, number);
        num_contacts++;
    }

    print_phone_book(phone_book, num_contacts);

    return 0;
}