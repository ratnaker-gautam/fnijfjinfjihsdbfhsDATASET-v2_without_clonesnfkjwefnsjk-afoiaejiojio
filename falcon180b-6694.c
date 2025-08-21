//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000

typedef struct {
    char name[50];
    char phone[15];
} entry;

entry phonebook[MAX_ENTRIES];
int num_entries = 0;

int main() {
    int choice;
    char name[50];
    char phone[15];

    while(1) {
        printf("\nPhonebook Menu:\n");
        printf("1. Add Entry\n");
        printf("2. Search Entry\n");
        printf("3. Delete Entry\n");
        printf("4. Print All Entries\n");
        printf("5. Exit\n");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                printf("\nEnter name: ");
                scanf("%s", name);
                printf("Enter phone number: ");
                scanf("%s", phone);
                add_entry(name, phone);
                break;

            case 2:
                printf("\nEnter name to search: ");
                scanf("%s", name);
                search_entry(name);
                break;

            case 3:
                printf("\nEnter name to delete: ");
                scanf("%s", name);
                delete_entry(name);
                break;

            case 4:
                print_all_entries();
                break;

            case 5:
                exit(0);

            default:
                printf("\nInvalid choice!\n");
        }
    }

    return 0;
}

void add_entry(char name[], char phone[]) {
    if(num_entries >= MAX_ENTRIES) {
        printf("\nPhonebook is full!\n");
        return;
    }

    strcpy(phonebook[num_entries].name, name);
    strcpy(phonebook[num_entries].phone, phone);
    num_entries++;
}

void search_entry(char name[]) {
    int i;

    for(i=0; i<num_entries; i++) {
        if(strcmp(phonebook[i].name, name) == 0) {
            printf("\nName: %s\nPhone Number: %s\n", phonebook[i].name, phonebook[i].phone);
        }
    }
}

void delete_entry(char name[]) {
    int i;

    for(i=0; i<num_entries; i++) {
        if(strcmp(phonebook[i].name, name) == 0) {
            strcpy(phonebook[i].name, "");
            strcpy(phonebook[i].phone, "");
            num_entries--;
            printf("\nEntry deleted successfully!\n");
        }
    }
}

void print_all_entries() {
    int i;

    for(i=0; i<num_entries; i++) {
        printf("\nName: %s\nPhone Number: %s\n", phonebook[i].name, phonebook[i].phone);
    }
}