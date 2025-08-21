//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[50];
    char phone[20];
} entry_t;

int main() {
    entry_t phonebook[MAX_ENTRIES];
    int num_entries = 0;

    // Initialize phonebook with default entries
    strcpy(phonebook[0].name, "John Doe");
    strcpy(phonebook[0].phone, "123-456-7890");
    strcpy(phonebook[1].name, "Jane Doe");
    strcpy(phonebook[1].phone, "987-654-3210");

    num_entries = 2;

    // Add new entries
    while (num_entries < MAX_ENTRIES) {
        printf("Enter name (or 'q' to quit): ");
        char name[50];
        scanf("%s", name);

        if (strcmp(name, "q") == 0) {
            break;
        }

        printf("Enter phone number: ");
        char phone[20];
        scanf("%s", phone);

        strcpy(phonebook[num_entries].name, name);
        strcpy(phonebook[num_entries].phone, phone);

        num_entries++;
    }

    // Print phonebook
    printf("\nPhonebook:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", phonebook[i].name, phonebook[i].phone);
    }

    return 0;
}