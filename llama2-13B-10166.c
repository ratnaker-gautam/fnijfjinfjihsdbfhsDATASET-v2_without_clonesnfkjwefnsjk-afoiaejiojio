//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20
#define MAX_ENTRIES 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char phone_number[MAX_PHONE_NUMBER_LENGTH];
} entry;

entry phone_book[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, char *phone_number) {
    if (num_entries == MAX_ENTRIES) {
        printf("Phone book is full! Cannot add any more entries.\n");
        return;
    }

    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].phone_number, phone_number);
    num_entries++;
}

void display_entries() {
    printf("Phone Book:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%d. %s %s\n", i + 1, phone_book[i].name, phone_book[i].phone_number);
    }
}

int main() {
    srand(time(NULL));

    // Add some entries to the phone book
    add_entry("John Doe", "555-1234");
    add_entry("Jane Doe", "555-5678");
    add_entry("Bob Smith", "555-9012");

    // Display the phone book
    display_entries();

    // Search for a specific entry
    char search_name[] = "John Doe";
    int found = 0;
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, search_name) == 0) {
            found = 1;
            printf("Found: %s %s\n", phone_book[i].name, phone_book[i].phone_number);
            break;
        }
    }

    if (!found) {
        printf("Not found: %s\n", search_name);
    }

    return 0;
}