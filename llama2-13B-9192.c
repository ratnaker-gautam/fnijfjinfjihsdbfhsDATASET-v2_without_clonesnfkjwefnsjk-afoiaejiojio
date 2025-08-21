//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define MAX_NAME_LENGTH 256
#define MAX_PHONE_NUMBER_LENGTH 32

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} contact_t;

void init_contacts(void);
void add_contact(const char *name, const char *phone_number);
void print_contacts(void);

contact_t contacts[10];
int num_contacts = 0;

int main(void) {
    init_contacts();

    // Add some contacts
    add_contact("John Doe", "555-1234");
    add_contact("Jane Smith", "555-5678");
    add_contact("Bob Johnson", "555-9012");

    // Print all contacts
    print_contacts();

    return 0;
}

void init_contacts(void) {
    memset(contacts, 0, sizeof(contacts));
    num_contacts = 0;
}

void add_contact(const char *name, const char *phone_number) {
    assert(name != NULL && phone_number != NULL);

    if (num_contacts >= sizeof(contacts) / sizeof(contacts[0])) {
        printf("Error: too many contacts\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    num_contacts++;
}

void print_contacts(void) {
    assert(num_contacts > 0);

    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("  %s (%s)\n", contacts[i].name, contacts[i].phone_number);
    }
}