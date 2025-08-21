//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_PHONE_NUMBERS 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_numbers[MAX_PHONE_NUMBERS][16];
    int num_phone_numbers;
} contact;

void add_contact(contact *phonebook, char *name, char *phone_number) {
    int i;
    for (i = 0; i < phonebook->num_phone_numbers; i++) {
        if (strcmp(phonebook->phone_numbers[i], phone_number) == 0) {
            printf("This phone number is already in the phonebook.\n");
            return;
        }
    }
    strcpy(phonebook->phone_numbers[phonebook->num_phone_numbers], phone_number);
    phonebook->num_phone_numbers++;
}

void search_contact(contact *phonebook, char *name) {
    int i;
    for (i = 0; i < phonebook->num_phone_numbers; i++) {
        if (strcmp(phonebook->name, name) == 0) {
            printf("Name: %s\n", phonebook->name);
            printf("Phone Numbers:\n");
            for (int j = 0; j < phonebook->num_phone_numbers; j++) {
                printf("%s\n", phonebook->phone_numbers[j]);
            }
            return;
        }
    }
    printf("Contact not found.\n");
}

void delete_contact(contact *phonebook, char *name) {
    int i, j;
    for (i = 0; i < phonebook->num_phone_numbers; i++) {
        if (strcmp(phonebook->name, name) == 0) {
            for (j = i; j < phonebook->num_phone_numbers - 1; j++) {
                strcpy(phonebook->phone_numbers[j], phonebook->phone_numbers[j + 1]);
            }
            phonebook->num_phone_numbers--;
            return;
        }
    }
    printf("Contact not found.\n");
}

int main() {
    contact phonebook;
    strcpy(phonebook.name, "John Doe");
    add_contact(&phonebook, "Jane Doe", "555-1234");
    add_contact(&phonebook, "Bob Smith", "555-5678");
    search_contact(&phonebook, "Jane Doe");
    delete_contact(&phonebook, "Bob Smith");
    search_contact(&phonebook, "Bob Smith");
    return 0;
}