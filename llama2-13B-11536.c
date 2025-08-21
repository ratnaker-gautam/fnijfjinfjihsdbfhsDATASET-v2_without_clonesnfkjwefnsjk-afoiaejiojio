//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PHONE_BOOK_SIZE 1000
#define NAME_LENGTH 20
#define PHONE_NUMBER_LENGTH 10

struct phone_book {
    char name[NAME_LENGTH];
    char phone_number[PHONE_NUMBER_LENGTH];
};

struct phone_book g_phone_book[PHONE_BOOK_SIZE];
int g_num_entries = 0;

void add_entry(char *name, char *phone_number) {
    if (g_num_entries < PHONE_BOOK_SIZE) {
        strcpy(g_phone_book[g_num_entries].name, name);
        strcpy(g_phone_book[g_num_entries].phone_number, phone_number);
        g_num_entries++;
    }
}

void print_entries() {
    for (int i = 0; i < g_num_entries; i++) {
        printf("%s: %s\n", g_phone_book[i].name, g_phone_book[i].phone_number);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        char name[NAME_LENGTH];
        char phone_number[PHONE_NUMBER_LENGTH];

        // Generate a random name and phone number
        for (int j = 0; j < NAME_LENGTH; j++) {
            name[j] = 'A' + (rand() % 26);
        }

        for (int j = 0; j < PHONE_NUMBER_LENGTH; j++) {
            phone_number[j] = '0' + (rand() % 10);
        }

        add_entry(name, phone_number);
    }

    print_entries();

    return 0;
}