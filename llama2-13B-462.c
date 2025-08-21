//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <assert.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_NUMBER_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char phone_number[MAX_PHONE_NUMBER_LEN];
} contact_t;

contact_t contacts[10];
int num_contacts = 0;

void add_contact(const char* name, const char* phone_number) {
    contact_t new_contact;
    strcpy(new_contact.name, name);
    strcpy(new_contact.phone_number, phone_number);
    contacts[num_contacts] = new_contact;
    num_contacts++;
}

void print_contacts() {
    for (int i = 0; i < num_contacts; i++) {
        printf("%d: %s %s\n", i, contacts[i].name, contacts[i].phone_number);
    }
}

void async_print_contacts() {
    for (int i = 0; i < num_contacts; i++) {
        printf("%d: %s %s\n", i, contacts[i].name, contacts[i].phone_number);
        // Do some async work here, e.g. call a function that does some I/O or CPU-intensive task
    }
}

int main() {
    add_contact("John Doe", "555-1234");
    add_contact("Jane Doe", "555-5678");
    add_contact("Bob Smith", "555-9012");

    // Do some async work here, e.g. call a function that does some I/O or CPU-intensive task
    async_print_contacts();

    return 0;
}