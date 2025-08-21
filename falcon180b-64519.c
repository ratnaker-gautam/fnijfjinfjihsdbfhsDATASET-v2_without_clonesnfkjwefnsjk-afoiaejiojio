//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct contact {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_CONTACT][20];
    int num_numbers;
} Contact;

void add_contact(Contact* phonebook, int size, char* name, char* number) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            for (int j = 0; j < phonebook[i].num_numbers; j++) {
                if (strcmp(phonebook[i].numbers[j], number) == 0) {
                    return;
                }
            }
            strcpy(phonebook[i].numbers[phonebook[i].num_numbers++], number);
            return;
        }
    }
    strcpy(phonebook[size].name, name);
    strcpy(phonebook[size].numbers[0], number);
    phonebook[size].num_numbers = 1;
    size++;
}

void delete_contact(Contact* phonebook, int size, char* name) {
    for (int i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            for (int j = i; j < size - 1; j++) {
                phonebook[j] = phonebook[j + 1];
            }
            size--;
            break;
        }
    }
}

void print_contacts(Contact* phonebook, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s:\n", phonebook[i].name);
        for (int j = 0; j < phonebook[i].num_numbers; j++) {
            printf("\t%s\n", phonebook[i].numbers[j]);
        }
    }
}

int main() {
    Contact phonebook[100];
    int size = 0;

    add_contact(phonebook, size, "John Doe", "555-1234");
    add_contact(phonebook, size, "Jane Doe", "555-5678");
    add_contact(phonebook, size, "Bob Smith", "555-4321");

    print_contacts(phonebook, size);

    delete_contact(phonebook, size, "John Doe");

    print_contacts(phonebook, size);

    return 0;
}