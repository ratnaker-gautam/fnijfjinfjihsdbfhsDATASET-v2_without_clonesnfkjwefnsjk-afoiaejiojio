//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 50
#define MAX_PHONE_LEN 20
#define MAX_ADDRESS_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDRESS_LEN];
} contact_t;

contact_t contacts[10];
int num_contacts = 0;

void add_contact(char *name, char *phone, char *address) {
    if (num_contacts == 10) {
        printf("Sorry, the phone book is full!\n");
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
        printf("Name: %s\n", contacts[i].name);
        printf("Phone: %s\n", contacts[i].phone);
        printf("Address: %s\n", contacts[i].address);
    }
}

int main() {
    srand(time(NULL));

    // Add some random contacts
    for (int i = 0; i < 5; i++) {
        char name[MAX_NAME_LEN];
        char phone[MAX_PHONE_LEN];
        char address[MAX_ADDRESS_LEN];

        // Generate random names, phones, and addresses
        int name_len = rand() % MAX_NAME_LEN + 1;
        int phone_len = rand() % MAX_PHONE_LEN + 1;
        int address_len = rand() % MAX_ADDRESS_LEN + 1;

        // Generate random names, phones, and addresses
        for (int j = 0; j < name_len; j++) {
            name[j] = 'a' + (rand() % 26);
        }

        for (int j = 0; j < phone_len; j++) {
            phone[j] = '0' + (rand() % 10);
        }

        for (int j = 0; j < address_len; j++) {
            address[j] = 'a' + (rand() % 26);
        }

        add_contact(name, phone, address);
    }

    print_contacts();

    return 0;
}