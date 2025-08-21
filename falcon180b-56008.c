//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_CONTACT][20];
    int num_numbers;
} Contact;

void add_contact(Contact* phone_book, int num_contacts, char* name, char* number) {
    if (num_contacts >= MAX_NUMBERS_PER_CONTACT) {
        printf("Error: Too many contacts for this person.\n");
        return;
    }

    strcpy(phone_book[num_contacts].numbers[phone_book[num_contacts].num_numbers], number);
    phone_book[num_contacts].num_numbers++;
}

void print_contact(Contact contact) {
    printf("Name: %s\n", contact.name);
    for (int i = 0; i < contact.num_numbers; i++) {
        printf("Number %d: %s\n", i + 1, contact.numbers[i]);
    }
}

void search_contact(Contact* phone_book, int num_contacts, char* name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            print_contact(phone_book[i]);
            return;
        }
    }

    printf("Contact not found.\n");
}

int main() {
    Contact phone_book[100];
    int num_contacts = 0;

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (strncmp(input, "add", 3) == 0) {
            char* name = strtok(input, " ");
            char* number = strtok(NULL, " ");

            add_contact(phone_book, num_contacts, name, number);
            num_contacts++;
        } else if (strncmp(input, "search", 6) == 0) {
            char* name = strtok(input, " ");

            search_contact(phone_book, num_contacts, name);
        }
    }

    return 0;
}