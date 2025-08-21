//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 200

struct entry {
    char name[30];
    char phone[15];
};

void add_entry(struct entry *book, int count, char *name, char *phone) {
    if (count >= MAX_ENTRIES) {
        printf("Phone book is full. Cannot add more entries.\n");
        return;
    }
    strcpy(book[count].name, name);
    strcpy(book[count].phone, phone);
    count++;
}

void display_entry(struct entry *book, int count) {
    printf("Name: %s\n", book[count].name);
    printf("Phone: %s\n", book[count].phone);
}

void search_entry(struct entry *book, int count, char *name) {
    int i;
    for (i = 0; i < count; i++) {
        if (strcmp(book[i].name, name) == 0) {
            printf("Name: %s\n", book[i].name);
            printf("Phone: %s\n", book[i].phone);
            return;
        }
    }
    printf("Entry not found.\n");
}

int main() {
    struct entry book[MAX_ENTRIES];
    int count = 0;

    add_entry(book, count, "John Doe", "123-456-7890");
    add_entry(book, count, "Jane Doe", "987-654-3210");

    display_entry(book, count);

    search_entry(book, count, "John Doe");

    return 0;
}