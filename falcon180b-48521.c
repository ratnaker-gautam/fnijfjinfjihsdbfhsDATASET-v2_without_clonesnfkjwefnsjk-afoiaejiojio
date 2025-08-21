//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_NAME_LENGTH 50
#define MAX_NUMBER_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
} entry_t;

void add_entry(entry_t* phonebook, int count, char* name, char* number) {
    if(count >= MAX_ENTRIES) {
        printf("Phone book is full.\n");
        return;
    }
    strcpy(phonebook[count].name, name);
    strcpy(phonebook[count].number, number);
    count++;
}

void display_entries(entry_t* phonebook, int count) {
    printf("Phone book entries:\n");
    for(int i=0; i<count; i++) {
        printf("%s - %s\n", phonebook[i].name, phonebook[i].number);
    }
}

void search_entry(entry_t* phonebook, int count, char* name) {
    int index = -1;
    for(int i=0; i<count; i++) {
        if(strcmp(phonebook[i].name, name) == 0) {
            index = i;
            break;
        }
    }
    if(index!= -1) {
        printf("Found entry for %s:\n", name);
        printf("%s - %s\n", phonebook[index].name, phonebook[index].number);
    } else {
        printf("No entry found for %s.\n", name);
    }
}

int main() {
    entry_t phonebook[MAX_ENTRIES];
    int count = 0;

    add_entry(phonebook, count, "John Doe", "555-1234");
    add_entry(phonebook, count, "Jane Doe", "555-5678");

    display_entries(phonebook, count);

    search_entry(phonebook, count, "John Doe");
    search_entry(phonebook, count, "Jane Doe");
    search_entry(phonebook, count, "Bob Smith");

    return 0;
}