//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: grateful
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

void display_menu() {
    printf("\nPhone Book Menu:\n");
    printf("1. Add Entry\n");
    printf("2. Search Entry\n");
    printf("3. Display All Entries\n");
    printf("4. Exit\n");
}

int search_entry(char* name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("\nName: %s\nPhone: %s\n", phonebook[i].name, phonebook[i].phone);
            return i;
        }
    }
    printf("\nEntry not found.\n");
    return -1;
}

void add_entry() {
    char name[50], phone[15];
    printf("\nEnter name: ");
    scanf("%s", name);
    printf("Enter phone number: ");
    scanf("%s", phone);

    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("\nEntry already exists.\n");
            return;
        }
    }

    if (num_entries >= MAX_ENTRIES) {
        printf("\nPhone book is full.\n");
        return;
    }

    strcpy(phonebook[num_entries].name, name);
    strcpy(phonebook[num_entries].phone, phone);
    num_entries++;

    printf("\nEntry added successfully.\n");
}

void display_all_entries() {
    int i;
    for (i = 0; i < num_entries; i++) {
        printf("\nName: %s\nPhone: %s\n", phonebook[i].name, phonebook[i].phone);
    }
}

int main() {
    int choice;

    while (1) {
        display_menu();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                char name[50];
                printf("\nEnter name to search: ");
                scanf("%s", name);
                int index = search_entry(name);
                if (index!= -1) {
                    printf("\nIndex of entry: %d\n", index);
                }
                break;
            case 3:
                display_all_entries();
                break;
            case 4:
                exit(0);
            default:
                printf("\nInvalid choice.\n");
        }
    }

    return 0;
}