//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_NUMBERS_PER_CONTACT 3

typedef struct contact {
    char name[MAX_NAME_LEN];
    int num_phone_numbers;
    char *phone_numbers[MAX_NUMBERS_PER_CONTACT];
} Contact;

void add_phone_number(Contact *contact) {
    int i;
    char input[MAX_NAME_LEN];

    printf("Enter a phone number for %s (or type 'done' to finish): ", contact->name);
    fgets(input, MAX_NAME_LEN, stdin);

    if (strcmp(input, "done") == 0) {
        return;
    }

    for (i = 0; i < contact->num_phone_numbers; i++) {
        if (contact->phone_numbers[i] == NULL) {
            contact->phone_numbers[i] = strdup(input);
            contact->num_phone_numbers++;
            break;
        }
    }
}

void print_contact(Contact *contact) {
    int i;

    printf("Name: %s\n", contact->name);
    printf("Phone numbers:\n");

    for (i = 0; i < contact->num_phone_numbers; i++) {
        printf("\t%s\n", contact->phone_numbers[i]);
    }
}

int main() {
    Contact romeo, juliet;

    strcpy(romeo.name, "Romeo");
    romeo.num_phone_numbers = 0;

    strcpy(juliet.name, "Juliet");
    juliet.num_phone_numbers = 0;

    add_phone_number(&romeo);
    add_phone_number(&romeo);
    add_phone_number(&romeo);

    add_phone_number(&juliet);
    add_phone_number(&juliet);

    print_contact(&romeo);
    print_contact(&juliet);

    return 0;
}