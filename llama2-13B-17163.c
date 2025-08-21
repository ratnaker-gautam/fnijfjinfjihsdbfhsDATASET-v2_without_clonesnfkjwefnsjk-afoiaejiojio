//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 25
#define MAX_PHONE_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
} contact_t;

contact_t contacts[10];
int num_contacts = 0;

void add_contact(char *name, char *phone);
void print_contacts();

int main() {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];

    // Add some contacts
    add_contact("Alice", "555-1234");
    add_contact("Bob", "555-5678");
    add_contact("Charlie", "555-9012");

    // Print all contacts
    print_contacts();

    return 0;
}

void add_contact(char *name, char *phone) {
    // Make sure the name and phone are not too long
    if (strlen(name) > MAX_NAME_LEN - 1) {
        printf("Name too long! Maximum is %d characters.\n", MAX_NAME_LEN);
        return;
    }
    if (strlen(phone) > MAX_PHONE_LEN - 1) {
        printf("Phone too long! Maximum is %d characters.\n", MAX_PHONE_LEN);
        return;
    }

    // Check if the contact already exists
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            printf("Contact already exists! Skipping...\n");
            return;
        }
    }

    // Add the contact to the end of the array
    memset(&contacts[num_contacts], 0, sizeof(contact_t));
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone, phone);
    num_contacts++;

    // Print a message if we added a new contact
    if (num_contacts == 1) {
        printf("First contact added! Now we have %d contacts.\n", num_contacts);
    }
}

void print_contacts() {
    for (int i = 0; i < num_contacts; i++) {
        printf("%d: %s (%s)\n", i + 1, contacts[i].name, contacts[i].phone);
    }
}