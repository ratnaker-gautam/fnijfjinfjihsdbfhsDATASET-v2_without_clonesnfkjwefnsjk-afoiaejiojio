//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONE_BOOK_SIZE 100
#define MAX_NAME_LEN 20
#define MAX_NUMBER_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];
} phone_book_entry_t;

phone_book_entry_t phone_book[PHONE_BOOK_SIZE];
int num_entries = 0;

void add_entry(char *name, char *number) {
    if (num_entries == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Sorry, cannot add any more entries.\n");
        return;
    }

    strcpy(phone_book[num_entries].name, name);
    strcpy(phone_book[num_entries].number, number);
    num_entries++;

    if (rand() % 2 == 0) {
        printf("Added %s %s to the phone book\n", phone_book[num_entries - 1].name, phone_book[num_entries - 1].number);
    } else {
        printf("Added %s %s to the phone book, but it's a secret\n", phone_book[num_entries - 1].name, phone_book[num_entries - 1].number);
    }
}

void lookup_entry(char *name) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(phone_book[i].name, name) == 0) {
            printf("Found %s %s in the phone book\n", phone_book[i].name, phone_book[i].number);
            return;
        }
    }

    printf("Sorry, no such entry in the phone book\n");
}

int main() {
    char name[MAX_NAME_LEN];
    char number[MAX_NUMBER_LEN];

    srand(time(NULL));

    while (1) {
        printf("Add a new entry: ");
        fgets(name, MAX_NAME_LEN, stdin);
        printf("Add a number: ");
        fgets(number, MAX_NUMBER_LEN, stdin);

        add_entry(name, number);
    }

    return 0;
}