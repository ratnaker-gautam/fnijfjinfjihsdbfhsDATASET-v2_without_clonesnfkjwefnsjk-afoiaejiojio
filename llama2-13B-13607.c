//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} contact;

contact* create_contact(char* name, char* phone_number) {
    contact* new_contact = (contact*) malloc(sizeof(contact));
    strcpy(new_contact->name, name);
    strcpy(new_contact->phone_number, phone_number);
    return new_contact;
}

void add_contact(contact** contacts, char* name, char* phone_number) {
    contact* new_contact = create_contact(name, phone_number);
    int i = 0;
    while (contacts[i] != NULL) {
        if (strcmp(contacts[i]->name, name) > 0) {
            break;
        }
        i++;
    }
    contacts[i] = new_contact;
}

void print_contacts(contact** contacts) {
    int i = 0;
    while (contacts[i] != NULL) {
        printf("%s %s\n", contacts[i]->name, contacts[i]->phone_number);
        i++;
    }
}

int main() {
    srand(time(NULL));
    contact** contacts = (contact**) malloc(sizeof(contact*) * 10);
    for (int i = 0; i < 10; i++) {
        char name[MAX_NAME_LENGTH];
        char phone_number[MAX_PHONE_NUMBER_LENGTH];
        int num = rand() % 10;
        switch (num) {
            case 0:
                strcpy(name, "John Doe");
                strcpy(phone_number, "555-1234");
                break;
            case 1:
                strcpy(name, "Jane Doe");
                strcpy(phone_number, "555-5678");
                break;
            case 2:
                strcpy(name, "Bob Smith");
                strcpy(phone_number, "555-9012");
                break;
            default:
                strcpy(name, "Unknown");
                strcpy(phone_number, "555-1111");
                break;
        }
        add_contact(contacts, name, phone_number);
    }
    print_contacts(contacts);
    return 0;
}