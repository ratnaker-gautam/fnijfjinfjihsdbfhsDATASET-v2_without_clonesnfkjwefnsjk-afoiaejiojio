//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact_t;

contact_t contacts[100];
int num_contacts = 0;

void add_contact(char *name, char *phone_number, char *email) {
    if (num_contacts >= 100) {
        printf("Error: Contact list is full. Please delete some contacts before adding new ones.\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    strcpy(contacts[num_contacts].email, email);

    num_contacts++;
}

void print_contacts() {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("%d. %s %s %s\n", i + 1, contacts[i].name, contacts[i].phone_number, contacts[i].email);
    }
}

int main() {
    srand(time(NULL));

    // Generate some random contacts
    for (int i = 0; i < 50; i++) {
        char name[MAX_NAME_LENGTH];
        char phone_number[MAX_PHONE_NUMBER_LENGTH];
        char email[MAX_EMAIL_LENGTH];

        // Generate random names, phone numbers, and emails
        for (int j = 0; j < 50; j++) {
            if (rand() % 2 == 0) {
                // Name
                snprintf(name, MAX_NAME_LENGTH, "Random Name %d", j);
            } else {
                // Phone number
                snprintf(phone_number, MAX_PHONE_NUMBER_LENGTH, "555-555-5555 ext. %d", j);
            }
        }

        add_contact(name, phone_number, email);
    }

    print_contacts();

    return 0;
}