//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_LEN 64
#define MAX_ADDR_LEN 128

typedef struct {
    char name[MAX_NAME_LEN];
    char phone[MAX_PHONE_LEN];
    char address[MAX_ADDR_LEN];
} contact_t;

void insert(contact_t *contacts, int num_contacts, char *name, char *phone, char *address);
void print(contact_t *contacts, int num_contacts);

int main() {
    contact_t contacts[10];
    int num_contacts = 0;

    // Example data
    char name1[] = "John Doe";
    char phone1[] = "555-1234";
    char address1[] = "123 Main St";
    char name2[] = "Jane Doe";
    char phone2[] = "555-5678";
    char address2[] = "456 Elm St";

    insert(contacts, sizeof(contacts) / sizeof(contact_t), name1, phone1, address1);
    insert(contacts, sizeof(contacts) / sizeof(contact_t), name2, phone2, address2);

    print(contacts, num_contacts);

    return 0;
}

void insert(contact_t *contacts, int num_contacts, char *name, char *phone, char *address) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strlen(name) < MAX_NAME_LEN && strlen(phone) < MAX_PHONE_LEN && strlen(address) < MAX_ADDR_LEN) {
            strcpy(contacts[i].name, name);
            strcpy(contacts[i].phone, phone);
            strcpy(contacts[i].address, address);
            break;
        }
    }
    if (i == num_contacts) {
        printf("Error: Contact data exceeds maximum length\n");
    }
}

void print(contact_t *contacts, int num_contacts) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("%s %s %s\n", contacts[i].name, contacts[i].phone, contacts[i].address);
    }
}