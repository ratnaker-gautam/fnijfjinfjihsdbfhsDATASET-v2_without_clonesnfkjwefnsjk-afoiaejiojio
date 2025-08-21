//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000

struct entry {
    char name[50];
    char phone[20];
};

void add_entry(struct entry* entries, int count, char* name, char* phone) {
    strcpy(entries[count].name, name);
    strcpy(entries[count].phone, phone);
    count++;
}

void display_entry(struct entry entry) {
    printf("%s - %s\n", entry.name, entry.phone);
}

void search_entry(struct entry* entries, int count, char* name) {
    int i;
    for(i=0; i<count; i++) {
        if(strcmp(entries[i].name, name) == 0) {
            display_entry(entries[i]);
            return;
        }
    }
    printf("Entry not found.\n");
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int count = 0;

    add_entry(entries, count, "John Doe", "555-1234");
    add_entry(entries, count, "Jane Smith", "555-5678");

    while(1) {
        printf("1. Add entry\n2. Search entry\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                char name[50], phone[20];
                printf("Enter name: ");
                scanf("%s", name);
                printf("Enter phone number: ");
                scanf("%s", phone);
                add_entry(entries, count, name, phone);
                break;
            case 2:
                char search_name[50];
                printf("Enter name to search: ");
                scanf("%s", search_name);
                search_entry(entries, count, search_name);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}