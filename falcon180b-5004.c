//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LEN 100
#define MAX_NUMBERS 10
#define MAX_NUMBER_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char numbers[MAX_NUMBERS][MAX_NUMBER_LEN];
    int num_numbers;
} Contact;

int main() {
    Contact contacts[100];
    int num_contacts = 0;
    char choice;
    do {
        printf("Phone Book\n");
        printf("1. Add contact\n");
        printf("2. Delete contact\n");
        printf("3. Search contact\n");
        printf("4. Display all contacts\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);
        switch(choice) {
            case '1':
                add_contact(contacts, &num_contacts);
                break;
            case '2':
                delete_contact(contacts, &num_contacts);
                break;
            case '3':
                search_contact(contacts, num_contacts);
                break;
            case '4':
                display_all_contacts(contacts, num_contacts);
                break;
            case '5':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice!= '5');
    return 0;
}

void add_contact(Contact contacts[], int* num_contacts) {
    printf("Enter name: ");
    scanf("%s", contacts[*num_contacts].name);
    printf("Enter number: ");
    scanf("%s", contacts[*num_contacts].numbers[0]);
    contacts[*num_contacts].num_numbers = 1;
    (*num_contacts)++;
}

void delete_contact(Contact contacts[], int* num_contacts) {
    printf("Enter name to delete: ");
    scanf("%s", contacts[0].name);
    for(int i=0; i<*num_contacts; i++) {
        if(strcmp(contacts[i].name, contacts[0].name) == 0) {
            for(int j=i; j<*num_contacts-1; j++) {
                strcpy(contacts[j].name, contacts[j+1].name);
                strcpy(contacts[j].numbers[0], contacts[j+1].numbers[0]);
                contacts[j].num_numbers = contacts[j+1].num_numbers;
            }
            (*num_contacts)--;
            break;
        }
    }
}

void search_contact(Contact contacts[], int num_contacts) {
    printf("Enter name to search: ");
    scanf("%s", contacts[0].name);
    for(int i=0; i<num_contacts; i++) {
        if(strcmp(contacts[i].name, contacts[0].name) == 0) {
            printf("Name: %s\n", contacts[i].name);
            printf("Numbers:\n");
            for(int j=0; j<contacts[i].num_numbers; j++) {
                printf("%s\n", contacts[i].numbers[j]);
            }
            break;
        }
    }
}

void display_all_contacts(Contact contacts[], int num_contacts) {
    printf("All contacts:\n");
    for(int i=0; i<num_contacts; i++) {
        printf("Name: %s\n", contacts[i].name);
        printf("Numbers:\n");
        for(int j=0; j<contacts[i].num_numbers; j++) {
            printf("%s\n", contacts[i].numbers[j]);
        }
        printf("\n");
    }
}