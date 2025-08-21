//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct contact {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_CONTACT][15];
    int num_of_numbers;
} Contact;

void add_contact(Contact* phonebook, int size, char* name, char* number) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            strcpy(phonebook[i].numbers[phonebook[i].num_of_numbers], number);
            phonebook[i].num_of_numbers++;
            return;
        }
    }
    strcpy(phonebook[size].name, name);
    strcpy(phonebook[size].numbers[0], number);
    phonebook[size].num_of_numbers = 1;
    size++;
}

void delete_contact(Contact* phonebook, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            memmove(&phonebook[i], &phonebook[i+1], (size-i-1)*sizeof(Contact));
            size--;
            return;
        }
    }
}

void search_contact(Contact* phonebook, int size, char* name) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("Name: %s\n", phonebook[i].name);
            printf("Number(s):");
            int j;
            for (j = 0; j < phonebook[i].num_of_numbers; j++) {
                printf(" %s", phonebook[i].numbers[j]);
            }
            printf("\n");
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    Contact phonebook[100];
    int size = 0;

    add_contact(phonebook, size, "John Doe", "123-456-7890");
    add_contact(phonebook, size, "Jane Doe", "987-654-3210");

    search_contact(phonebook, size, "John Doe");

    delete_contact(phonebook, size, "John Doe");

    search_contact(phonebook, size, "John Doe");

    return 0;
}