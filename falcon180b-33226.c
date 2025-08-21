//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[50];
    char phone_number[15];
} entry;

void add_entry(entry* entries, int num_entries, char* name, char* phone_number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Phone book is full.\n");
        return;
    }
    strcpy(entries[num_entries].name, name);
    strcpy(entries[num_entries].phone_number, phone_number);
    num_entries++;
}

void display_entries(entry* entries, int num_entries) {
    printf("Phone book:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].name, entries[i].phone_number);
    }
}

void search_entry(entry* entries, int num_entries, char* name) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Found entry:\n");
            printf("%s - %s\n", entries[i].name, entries[i].phone_number);
        }
    }
}

int main() {
    entry phone_book[MAX_ENTRIES];
    int num_entries = 0;

    char choice;
    do {
        printf("Phone book options:\n");
        printf("1. Add entry\n");
        printf("2. Display entries\n");
        printf("3. Search entry\n");
        printf("4. Quit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char name[50];
                char phone_number[15];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter phone number: ");
                scanf("%s", phone_number);
                add_entry(phone_book, num_entries, name, phone_number);
                break;
            case '2':
                display_entries(phone_book, num_entries);
                break;
            case '3':
                char search_name[50];
                printf("Enter name to search: ");
                scanf("%s", search_name);
                search_entry(phone_book, num_entries, search_name);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= '4');

    return 0;
}