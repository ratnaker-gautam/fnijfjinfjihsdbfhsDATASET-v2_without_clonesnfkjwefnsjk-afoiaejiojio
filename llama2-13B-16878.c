//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32
#define MAX_ADDRESS_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} contact_t;

#define MAX_CONTACTS 100

contact_t contacts[MAX_CONTACTS];
int num_contacts = 0;

void add_contact(const char* name, const char* phone_number, const char* address);
void print_contacts();

int main() {
    add_contact("John Doe", "555-1234", "123 Main St");
    add_contact("Jane Doe", "555-5678", "456 Elm St");
    add_contact("Bob Smith", "555-9012", "789 Oak St");

    print_contacts();

    return 0;
}

void add_contact(const char* name, const char* phone_number, const char* address) {
    if (num_contacts >= MAX_CONTACTS) {
        printf("Error: maximum number of contacts reached\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    strcpy(contacts[num_contacts].address, address);
    num_contacts++;
}

void print_contacts() {
    int i;

    for (i = 0; i < num_contacts; i++) {
        printf("%d: %s %s %s\n", i, contacts[i].name, contacts[i].phone_number, contacts[i].address);
    }
}