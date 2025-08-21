//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBER_LENGTH 15

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} contact;

int main() {
    int num_contacts = 0;
    contact phone_book[100];

    char choice;
    do {
        printf("Phone Book\n");
        printf("A - Add contact\n");
        printf("S - Search contact\n");
        printf("D - Delete contact\n");
        printf("Q - Quit\n");
        scanf("%c", &choice);

        switch(choice) {
            case 'A':
                printf("Enter name: ");
                scanf("%s", phone_book[num_contacts].name);
                printf("Enter number: ");
                scanf("%s", phone_book[num_contacts].number);
                num_contacts++;
                break;
            case 'S':
                printf("Enter name to search: ");
                char search_name[MAX_NAME_LENGTH];
                scanf("%s", search_name);
                search_contact(search_name, phone_book, num_contacts);
                break;
            case 'D':
                printf("Enter name to delete: ");
                char del_name[MAX_NAME_LENGTH];
                scanf("%s", del_name);
                delete_contact(del_name, phone_book, num_contacts);
                break;
            case 'Q':
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while(choice!= 'Q');

    return 0;
}

void search_contact(char* name, contact* phone_book, int num_contacts) {
    int i;
    for(i=0; i<num_contacts; i++) {
        if(strcmp(name, phone_book[i].name) == 0) {
            printf("Name: %s\n", phone_book[i].name);
            printf("Number: %s\n", phone_book[i].number);
        }
    }
}

void delete_contact(char* name, contact* phone_book, int num_contacts) {
    int i;
    for(i=0; i<num_contacts; i++) {
        if(strcmp(name, phone_book[i].name) == 0) {
            strcpy(phone_book[i].name, "");
            strcpy(phone_book[i].number, "");
            printf("Contact deleted\n");
            return;
        }
    }
    printf("Contact not found\n");
}