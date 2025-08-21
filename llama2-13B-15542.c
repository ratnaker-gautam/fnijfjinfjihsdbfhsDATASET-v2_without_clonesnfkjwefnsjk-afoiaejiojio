//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 20
#define MAX_ADDRESS_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
} contact_t;

contact_t contacts[50];
int num_contacts = 0;

void add_contact(char *name, char *phone, char *address) {
    if (num_contacts >= sizeof(contacts) / sizeof(contacts[0])) {
        printf("Error: too many contacts! Maximum limit reached.\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone, phone);
    strcpy(contacts[num_contacts].address, address);
    num_contacts++;
}

void print_contacts() {
    int i;

    for (i = 0; i < num_contacts; i++) {
        printf("%d. %s %s %s\n", i + 1, contacts[i].name, contacts[i].phone, contacts[i].address);
    }
}

int main() {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];

    // Example usage
    add_contact("John Doe", "555-1234", "123 Main St");
    add_contact("Jane Doe", "555-5678", "456 Elm St");
    add_contact("Bob Smith", "555-9012", "789 Oak St");

    print_contacts();

    return 0;
}