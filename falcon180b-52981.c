//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} Contact;

void add_contact(Contact* phonebook, int size, int* num_contacts, char* name, char* number) {
    if (*num_contacts >= size) {
        printf("Phone book is full.\n");
        return;
    }

    strcpy(phonebook[*num_contacts].name, name);
    strcpy(phonebook[*num_contacts].number, number);

    (*num_contacts)++;
}

void search_contact(Contact* phonebook, int size, int num_contacts, char* name) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("Name: %s\nNumber: %s\n", phonebook[i].name, phonebook[i].number);
            return;
        }
    }

    printf("Contact not found.\n");
}

void delete_contact(Contact* phonebook, int size, int* num_contacts, char* name) {
    int i;
    for (i = 0; i < *num_contacts; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            memmove(&phonebook[i], &phonebook[i + 1], (*num_contacts - i - 1) * sizeof(Contact));
            (*num_contacts)--;
            return;
        }
    }

    printf("Contact not found.\n");
}

void print_phonebook(Contact* phonebook, int num_contacts) {
    printf("Name\tNumber\n");
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("%s\t%s\n", phonebook[i].name, phonebook[i].number);
    }
}

int main() {
    Contact phonebook[100];
    int num_contacts = 0;

    add_contact(phonebook, 100, &num_contacts, "John Doe", "555-1234");
    add_contact(phonebook, 100, &num_contacts, "Jane Smith", "555-5678");

    print_phonebook(phonebook, num_contacts);

    search_contact(phonebook, 100, num_contacts, "John Doe");
    delete_contact(phonebook, 100, &num_contacts, "John Doe");

    print_phonebook(phonebook, num_contacts);

    return 0;
}