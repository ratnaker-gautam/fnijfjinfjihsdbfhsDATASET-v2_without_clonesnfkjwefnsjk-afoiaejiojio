//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PHONE_BOOK_SIZE 100

typedef struct phone_book {
    char name[50];
    char number[20];
} phone_book;

phone_book phone_book_array[PHONE_BOOK_SIZE];
int num_entries = 0;

void add_entry(char *name, char *number) {
    if (num_entries == PHONE_BOOK_SIZE) {
        printf("Phone book is full! Please delete some entries before adding more.\n");
        return;
    }

    strcpy(phone_book_array[num_entries].name, name);
    strcpy(phone_book_array[num_entries].number, number);
    num_entries++;
}

void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index! Please try again.\n");
        return;
    }

    strcpy(phone_book_array[index].name, "");
    strcpy(phone_book_array[index].number, "");
    num_entries--;
}

void search_entry(char *name) {
    int i;
    for (i = 0; i < num_entries; i++) {
        if (strcmp(name, phone_book_array[i].name) == 0) {
            printf("Found entry: %s %s\n", phone_book_array[i].name, phone_book_array[i].number);
            return;
        }
    }

    printf("No such entry found.\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < PHONE_BOOK_SIZE; i++) {
        char name[50];
        char number[20];
        int j;

        for (j = 0; j < 50; j++) {
            name[j] = 'A' + (rand() % 26);
        }

        for (j = 0; j < 20; j++) {
            number[j] = '0' + (rand() % 10);
        }

        add_entry(name, number);
    }

    for (int i = 0; i < num_entries; i++) {
        search_entry(phone_book_array[i].name);
    }

    return 0;
}