//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBERS_PER_CONTACT 5

typedef struct contact {
    char name[MAX_NAME_LENGTH];
    char numbers[MAX_NUMBERS_PER_CONTACT][20];
    int num_numbers;
} Contact;

typedef struct phonebook {
    Contact contacts[100];
    int num_contacts;
} Phonebook;

void init_phonebook(Phonebook* pb) {
    pb->num_contacts = 0;
}

void add_contact(Phonebook* pb, char* name, char* number) {
    if (pb->num_contacts >= 100) {
        printf("Cannot add more than 100 contacts.\n");
        return;
    }
    int i;
    for (i = 0; i < pb->num_contacts; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            printf("Contact already exists.\n");
            return;
        }
    }
    strcpy(pb->contacts[pb->num_contacts].name, name);
    strcpy(pb->contacts[pb->num_contacts].numbers[pb->contacts[pb->num_contacts].num_numbers++], number);
    pb->num_contacts++;
}

void print_contact(Contact* c) {
    printf("Name: %s\n", c->name);
    int i;
    for (i = 0; i < c->num_numbers; i++) {
        printf("Number %d: %s\n", i+1, c->numbers[i]);
    }
}

void search_contact(Phonebook* pb, char* name) {
    int i;
    for (i = 0; i < pb->num_contacts; i++) {
        if (strcmp(pb->contacts[i].name, name) == 0) {
            print_contact(&pb->contacts[i]);
        }
    }
}

int main() {
    Phonebook pb;
    init_phonebook(&pb);
    while (1) {
        printf("1. Add contact\n2. Search contact\n3. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1: {
                char name[MAX_NAME_LENGTH];
                char number[20];
                printf("Enter contact name: ");
                scanf("%s", name);
                printf("Enter contact number: ");
                scanf("%s", number);
                add_contact(&pb, name, number);
                break;
            }
            case 2: {
                char name[MAX_NAME_LENGTH];
                printf("Enter contact name to search: ");
                scanf("%s", name);
                search_contact(&pb, name);
                break;
            }
            case 3: {
                exit(0);
            }
            default: {
                printf("Invalid choice.\n");
            }
        }
    }
    return 0;
}