//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 20
#define MAX_PHONE_NUMBER_LENGTH 15
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry;

entry phone_book[MAX_ENTRIES];
int num_entries = 0;

void insert_entry(char *name, char *phone_number);
void search_entry(char *name);
void delete_entry(char *name);

int main() {
    insert_entry("John Doe", "555-1234");
    insert_entry("Jane Doe", "555-5678");
    insert_entry("Bob Smith", "555-9012");
    search_entry("John Doe");
    delete_entry("Jane Doe");

    return 0;
}

void insert_entry(char *name, char *phone_number) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Error: Duplicate entry\n");
            return;
        }
    }

    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone_number, phone_number);
    num_entries++;

    if (num_entries == MAX_ENTRIES) {
        printf("Error: Phone book is full\n");
    }
}

void search_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found entry: %s %s\n", phone_book[i].name, phone_book[i].phone_number);
            return;
        }
    }

    printf("Not found\n");
}

void delete_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            memmove(phone_book + i, phone_book + i + 1, (num_entries - i - 1) * sizeof(entry));
            num_entries--;
            break;
        }
    }

    if (num_entries == 0) {
        printf("Error: Entry not found\n");
    }
}