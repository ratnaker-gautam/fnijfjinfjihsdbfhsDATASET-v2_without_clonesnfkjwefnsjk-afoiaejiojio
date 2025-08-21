//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 32
#define MAX_NUM_LEN 16

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUM_LEN];
} Contact;

Contact *contacts;
int num_contacts = 0;

void add_contact(char *name, char *number) {
    if (num_contacts >= 100) {
        printf("Error: Phone book is full.\n");
        return;
    }

    Contact *contact = &contacts[num_contacts++];
    strcpy(contact->name, name);
    strcpy(contact->number, number);
}

void print_contact(Contact *contact) {
    printf("%s: %s\n", contact->name, contact->number);
}

void print_all_contacts() {
    for (int i = 0; i < num_contacts; i++) {
        print_contact(&contacts[i]);
    }
}

int find_contact(char *name) {
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

void delete_contact(char *name) {
    int index = find_contact(name);
    if (index == -1) {
        printf("Error: Contact not found.\n");
        return;
    }

    num_contacts--;
    contacts[index] = contacts[num_contacts];
}

int main() {
    contacts = malloc(100 * sizeof(Contact));
    if (contacts == NULL) {
        printf("Error: Could not allocate memory for phone book.\n");
        return EXIT_FAILURE;
    }

    add_contact("John Doe", "555-1212");
    add_contact("Jane Doe", "555-1213");
    add_contact("Bill Smith", "555-1214");
    add_contact("Mary Smith", "555-1215");

    print_all_contacts();

    delete_contact("Jane Doe");

    print_all_contacts();

    free(contacts);

    return 0;
}