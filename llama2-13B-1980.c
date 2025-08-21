//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 20
#define MAX_ADDRESS_LEN 1024

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
} contact_t;

contact_t contacts[10];
int num_contacts = 0;

void add_contact(char *name, char *phone, char *address) {
    if (num_contacts >= 10) {
        printf("Oops, the phone book is full! 😔\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone, phone);
    strcpy(contacts[num_contacts].address, address);
    num_contacts++;

    printf("New contact added! 😊\n");
}

void print_contacts() {
    printf("Here are the contacts in my phone book:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("Name: %s\nPhone: %s\nAddress: %s\n",
            contacts[i].name, contacts[i].phone, contacts[i].address);
    }
}

int main() {
    srand(time(NULL));  // for fun randomness! 😜

    add_contact("Alice", "555-1234", "123 Main St");
    add_contact("Bob", "555-5678", "456 Elm St");
    add_contact("Charlie", "555-9012", "789 Oak St");

    print_contacts();

    return 0;
}