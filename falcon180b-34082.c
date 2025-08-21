//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_CONTACT][20];
    int num_numbers;
} Contact;

void add_contact(Contact* phonebook, int num_contacts, char* name, char* number) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            strcpy(phonebook[i].numbers[phonebook[i].num_numbers], number);
            phonebook[i].num_numbers++;
            return;
        }
    }

    strcpy(phonebook[num_contacts].name, name);
    strcpy(phonebook[num_contacts].numbers[0], number);
    phonebook[num_contacts].num_numbers = 1;
    num_contacts++;
}

void delete_contact(Contact* phonebook, int num_contacts, char* name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            for (int j = i; j < num_contacts - 1; j++) {
                phonebook[j] = phonebook[j + 1];
            }
            num_contacts--;
            return;
        }
    }
}

void print_contact(Contact contact) {
    printf("Name: %s\n", contact.name);
    printf("Numbers:\n");
    for (int i = 0; i < contact.num_numbers; i++) {
        printf("  %s\n", contact.numbers[i]);
    }
}

void print_phonebook(Contact* phonebook, int num_contacts) {
    printf("Phonebook:\n");
    for (int i = 0; i < num_contacts; i++) {
        print_contact(phonebook[i]);
    }
}

int main() {
    Contact phonebook[100];
    int num_contacts = 0;

    add_contact(phonebook, num_contacts, "Alice", "123-456-7890");
    add_contact(phonebook, num_contacts, "Bob", "987-654-3210");
    add_contact(phonebook, num_contacts, "Charlie", "555-555-5555");

    print_phonebook(phonebook, num_contacts);

    delete_contact(phonebook, num_contacts, "Alice");

    print_phonebook(phonebook, num_contacts);

    return 0;
}