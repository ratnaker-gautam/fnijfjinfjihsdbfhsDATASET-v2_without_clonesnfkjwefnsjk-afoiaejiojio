//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100
#define PHONE_NUMBER_LENGTH 10

struct phone_book {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];
};

struct phone_book g_phone_book[PHONE_BOOK_SIZE];
int g_num_entries = 0;

void add_entry(char *name, char *phone_number) {
    if (g_num_entries >= PHONE_BOOK_SIZE) {
        printf("Surprise! The phone book is full! :O\n");
        return;
    }

    strcpy(g_phone_book[g_num_entries].name, name);
    strcpy(g_phone_book[g_num_entries].phone_number, phone_number);
    g_num_entries++;

    printf("Entry added successfully! :D\n");
}

void search_entry(char *name) {
    int i;
    for (i = 0; i < g_num_entries; i++) {
        if (strcmp(g_phone_book[i].name, name) == 0) {
            printf("Found! %s's phone number is %s\n", name, g_phone_book[i].phone_number);
            return;
        }
    }

    printf("Oops! %s not found in the phone book :(\n", name);
}

int main() {
    char name[50];
    char phone_number[PHONE_NUMBER_LENGTH];

    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        printf("Add a new entry: ");
        fgets(name, 50, stdin);
        printf("Add a new phone number: ");
        fgets(phone_number, PHONE_NUMBER_LENGTH, stdin);
        add_entry(name, phone_number);
    }

    for (int i = 0; i < 10; i++) {
        printf("Search for %s: ", name[i]);
        search_entry(name[i]);
    }

    return 0;
}