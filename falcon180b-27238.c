//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBERS_PER_NAME 3
#define MAX_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_numbers;
    char numbers[MAX_NUMBERS_PER_NAME][MAX_NUMBER_LENGTH];
} Contact;

void add_contact(Contact* contacts, int num_contacts, char* name, char* number) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            strcpy(contacts[i].numbers[contacts[i].num_numbers++], number);
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].numbers[0], number);
    contacts[num_contacts].num_numbers = 1;
    num_contacts++;
}

void print_contacts(Contact* contacts, int num_contacts) {
    int i, j;
    for (i = 0; i < num_contacts; i++) {
        printf("%s:\n", contacts[i].name);
        for (j = 0; j < contacts[i].num_numbers; j++) {
            printf("\t%s\n", contacts[i].numbers[j]);
        }
    }
}

void delete_contact(Contact* contacts, int num_contacts, char* name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            memmove(&contacts[i], &contacts[i+1], sizeof(Contact) * (num_contacts - i - 1));
            num_contacts--;
            return;
        }
    }
}

void search_contact(Contact* contacts, int num_contacts, char* name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            print_contacts(&contacts[i], contacts[i].num_numbers);
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    Contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "John Doe", "555-1234");
    add_contact(contacts, num_contacts, "Jane Doe", "555-5678");
    add_contact(contacts, num_contacts, "Bob Smith", "555-9012");

    print_contacts(contacts, num_contacts);

    delete_contact(contacts, num_contacts, "Bob Smith");

    print_contacts(contacts, num_contacts);

    search_contact(contacts, num_contacts, "Jane Doe");

    return 0;
}