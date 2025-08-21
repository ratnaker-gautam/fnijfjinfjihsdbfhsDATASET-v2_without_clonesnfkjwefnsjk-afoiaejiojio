//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ADDRESS_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} contact_t;

contact_t contacts[10];
int num_contacts = 0;

void add_contact(char *name, char *phone_number, char *address) {
    if (num_contacts == 10) {
        printf("Sorry, the phone book is full!\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    strcpy(contacts[num_contacts].address, address);
    num_contacts++;
}

void list_contacts() {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("%d: %s %s %s\n", i, contacts[i].name, contacts[i].phone_number, contacts[i].address);
    }
}

int main() {
    srand(time(NULL));

    // Add some contacts
    add_contact("John Doe", "555-1234", "123 Main St");
    add_contact("Jane Doe", "555-5678", "456 Elm St");
    add_contact("Bob Smith", "555-9012", "789 Oak St");

    // List all the contacts
    list_contacts();

    return 0;
}