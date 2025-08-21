//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[20];
    char phone[15];
} entry;

void add_entry(entry* phonebook, int count, char* name, char* phone) {
    if (count < MAX_ENTRIES) {
        strcpy(phonebook[count].name, name);
        strcpy(phonebook[count].phone, phone);
        count++;
    } else {
        printf("Phone book is full.\n");
    }
}

void delete_entry(entry* phonebook, int count, char* name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            memmove(&phonebook[i], &phonebook[i+1], (count - i - 1) * sizeof(entry));
            count--;
            break;
        }
    }
}

void search_entry(entry* phonebook, int count, char* name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(phonebook[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", phonebook[i].name, phonebook[i].phone);
            break;
        }
    }
}

int main() {
    entry phonebook[MAX_ENTRIES];
    int count = 0;

    add_entry(phonebook, count, "John Doe", "123-456-7890");
    add_entry(phonebook, count, "Jane Doe", "987-654-3210");

    search_entry(phonebook, count, "John Doe");

    delete_entry(phonebook, count, "Jane Doe");

    return 0;
}