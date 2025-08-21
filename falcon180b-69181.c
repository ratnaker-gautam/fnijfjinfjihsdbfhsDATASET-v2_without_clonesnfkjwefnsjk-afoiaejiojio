//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LEN 100
#define MAX_NUMBER_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} entry_t;

entry_t phone_book[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* name, char* number) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Phone book is full.\n");
        return;
    }

    strncpy(phone_book[num_entries].name, name, MAX_NAME_LEN);
    strncpy(phone_book[num_entries].number, number, MAX_NUMBER_LEN);

    num_entries++;
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Invalid entry index.\n");
        return;
    }

    num_entries--;

    for (int i = index; i < num_entries; i++) {
        strncpy(phone_book[i].name, phone_book[i+1].name, MAX_NAME_LEN);
        strncpy(phone_book[i].number, phone_book[i+1].number, MAX_NUMBER_LEN);
    }
}

void search_entry(char* name) {
    int index = -1;

    for (int i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: Entry not found.\n");
        return;
    }

    printf("Name: %s\n", phone_book[index].name);
    printf("Number: %s\n", phone_book[index].number);
}

int main() {
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");

    search_entry("John Doe");
    search_entry("Jane Doe");

    delete_entry(0);

    search_entry("John Doe");
    search_entry("Jane Doe");

    return 0;
}