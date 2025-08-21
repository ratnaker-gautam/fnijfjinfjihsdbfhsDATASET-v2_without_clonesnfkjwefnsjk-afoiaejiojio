//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    int num_numbers;
    int numbers[MAX_NUMBERS_PER_CONTACT];
} Contact;

void add_contact(Contact* contacts, int num_contacts, char* name, int number) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            contacts[i].numbers[contacts[i].num_numbers++] = number;
            return;
        }
    }
    strcpy(contacts[num_contacts].name, name);
    contacts[num_contacts].numbers[0] = number;
    contacts[num_contacts].num_numbers = 1;
    num_contacts++;
}

void print_contacts(Contact* contacts, int num_contacts) {
    int i, j;
    for (i = 0; i < num_contacts; i++) {
        printf("%s:\n", contacts[i].name);
        for (j = 0; j < contacts[i].num_numbers; j++) {
            printf("  %d\n", contacts[i].numbers[j]);
        }
    }
}

int main() {
    Contact contacts[100];
    int num_contacts = 0;

    add_contact(contacts, num_contacts, "Alice", 123456);
    add_contact(contacts, num_contacts, "Bob", 789012);
    add_contact(contacts, num_contacts, "Charlie", 345678);
    add_contact(contacts, num_contacts, "Alice", 987654);

    print_contacts(contacts, num_contacts);

    return 0;
}